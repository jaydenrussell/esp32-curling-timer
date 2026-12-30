#pragma once

// SettingsStore: pitimer editor.py SettingsStore port — version-checked,
// validated, backed up, atomic-replace writes of the live settings file.
// Filesystem access goes through StoreFs so store.cpp is platform neutral:
//   make_std_store_fs()  — <filesystem> implementation for host tests
//   make_posix_store_fs() — POSIX/VFS implementation for the device (SPIFFS)

#include <cstdint>
#include <functional>
#include <mutex>
#ifdef ESP_PLATFORM
#include <atomic>
#endif
#include <string>
#include <vector>

namespace esphome {
namespace curling_engine {

constexpr int BACKUPS_KEPT = 30;
constexpr const char *BACKUP_DIR_NAME = "backups";
constexpr const char *CONFLICT_MESSAGE =
    "the settings file changed since you loaded it; reload and try again";

// Content hash version tag: sha256hex(data)[:16] (editor.py file_version).
std::string file_version(const std::string &data);

// BACKUP_NAME_RE = ^[\w.-]+\.yml$ (ASCII \w).
bool backup_name_ok(const std::string &name);

class StoreFs {
 public:
  virtual ~StoreFs() = default;
  virtual bool read_bytes(const std::string &path, std::string *out) = 0;
  virtual bool write_bytes(const std::string &path, const std::string &data) = 0;
  virtual bool exists(const std::string &path) = 0;
  virtual bool remove(const std::string &path) = 0;  // missing ok
  virtual bool rename(const std::string &from, const std::string &to) = 0;
  virtual bool copy(const std::string &from, const std::string &to) = 0;
  virtual bool mkdir_p(const std::string &path) = 0;  // exist ok
  // Plain file names (not paths), regular files only; order irrelevant.
  virtual bool list_files(const std::string &dir, std::vector<std::string> *names) = 0;
  virtual bool file_size(const std::string &path, uint64_t *size) = 0;
  // errno from the last failed operation (0 when the last call succeeded or
  // the backend does not report it); used to explain backup failures.
  virtual int last_errno() const { return 0; }
};

StoreFs *make_std_store_fs();
StoreFs *make_posix_store_fs();

enum class StoreStatus {
  OK,
  CONFLICT,  // 409
  INVALID,   // 422
  IO,        // 500
};

struct BackupInfo {
  std::string name;
  uint64_t size;
  long long mtime;  // epoch seconds parsed from the backup's filename stamp
};

// change returns false + err when the transformation fails (maps to INVALID,
// mirroring python change() raising EditorError inside update()).
using StoreChangeFn = std::function<bool(const std::string &text, std::string *changed,
                                         std::string *err)>;

class SettingsStore {
 public:
  SettingsStore(StoreFs *fs, const std::string &settings_fn,
                int backups_kept = BACKUPS_KEPT);

  StoreStatus read(std::string *text, std::string *version, std::string *err);
  StoreStatus validate(const std::string &text, std::string *err);
  StoreStatus save(const std::string &text, const std::string *expected_version,
                   std::string *new_version, std::string *err);
  StoreStatus update(const StoreChangeFn &change, const std::string *expected_version,
                     std::string *new_version, std::string *err);
  StoreStatus backups(std::vector<BackupInfo> *out, std::string *err);
  StoreStatus read_backup(const std::string &name, std::string *text, std::string *err);

  // Result of the automatic backup for the most recent save attempt. The web
  // editor surfaces this so a failed backup can never pass silently: the
  // settings still save (the backup is best-effort), but the operator must be
  // told that no restore point exists for that change.
  // Monotonic generation counter: incremented every time the settings file
  // is successfully written. Readers can compare against a previously observed
  // value to skip re-reading the file when nothing changed — avoiding flash
  // I/O, CRC32 and SHA-256 on every 1 Hz tick when idle.
  uint64_t generation() const {
    std::lock_guard<std::mutex> guard(lock_);
    return generation_;
  }
  // Monotonic counter bumped whenever a rolling backup is successfully written.
  // The /api/backups list can be cached against it (plus the last backup
  // status) so listing 30 files on every poll is avoided.
  uint64_t backup_generation() const {
    std::lock_guard<std::mutex> guard(lock_);
    return backup_generation_;
  }
  bool last_backup_ok() const {
    std::lock_guard<std::mutex> guard(lock_);
    return last_backup_ok_;
  }
  bool last_backup_attempted() const {
    std::lock_guard<std::mutex> guard(lock_);
    return last_backup_attempted_;
  }
  std::string last_backup_error() const {
    std::lock_guard<std::mutex> guard(lock_);
    return last_backup_error_;
  }
  // Directory backups currently live in: <settings dir>/backups unless the
  // preferred subdirectory could not be created and the settings directory
  // was used instead (sticky fallback).
  std::string backup_dir() const {
    std::lock_guard<std::mutex> guard(lock_);
    return backup_dir_;
  }
  std::string settings_dir() const {
    std::lock_guard<std::mutex> guard(lock_);
    return dir_;
  }

 private:
  StoreStatus read_unlocked(std::string *text, std::string *version, std::string *err);
  StoreStatus list_backups(std::vector<BackupInfo> *out, std::string *err);
  StoreStatus save_locked(const std::string &text, const std::string *expected_version,
                          std::string *new_version, std::string *err);
  StoreStatus validate_locked(const std::string &text, std::string *err);
  bool backup_locked(std::string *err);
  bool restore_latest_backup(std::string *err);
  std::string backup_name() const;

  StoreFs *fs_;
  std::string path_;
  std::string dir_;
  std::string stem_;  // settings file name without the .yml suffix
  std::string tmp_path_;
  std::string backup_dir_;
  int backups_kept_;
  // Once the preferred backups subdirectory cannot be created we keep backups
  // next to the settings file instead of failing every save; this is sticky
  // so the list never switches directories under the operator.
  bool backup_dir_fallback_ = false;
  bool last_backup_ok_ = true;  // no failed backup yet
  bool last_backup_attempted_ = false;
  std::string last_backup_error_;
  // Incremented on every successful settings file write. Starts at 0; the
  // first save bumps it to 1 so a cached generation of 0 means "never saved".
  uint64_t generation_ = 0;
  // Incremented whenever a rolling backup is successfully copied. Separate
  // from generation_ because a backup can also be created independently of a
  // settings write in future store operations.
  uint64_t backup_generation_ = 0;
  mutable std::mutex lock_;

  bool ensure_backup_dir(std::string *err);
};

// Display pause coordination: flash I/O sets this flag so the LVGL tick
// can skip pushes during writes (avoids blue flicker on the LT8912B).
#ifdef ESP_PLATFORM
extern std::atomic<bool> g_display_paused;
extern std::atomic<uint32_t> g_fs_write_ops;
extern std::atomic<uint64_t> g_fs_write_bytes;
extern std::atomic<uint32_t> g_fs_pause_ms_total;
extern std::atomic<uint32_t> g_fs_last_pause_ms;
extern std::atomic<uint32_t> g_fs_last_write_ms;
extern std::atomic<uint64_t> g_fs_last_write_bytes;
#endif

}  // namespace curling_engine
}  // namespace esphome
