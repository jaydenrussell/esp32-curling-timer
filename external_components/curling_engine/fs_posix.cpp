// POSIX/VFS StoreFs for the device (SPIFFS). Only compiled by the ESPHome
// build (plain POSIX APIs; host tests link fs_std.cpp instead).

#include <dirent.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#ifdef ESP_PLATFORM
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#endif

#ifdef ESP_PLATFORM
#include <esp_timer.h>
#endif
#include <cerrno>
#include <string>
#include <vector>

#include "esp_log.h"
#include "store.h"

namespace esphome {
namespace curling_engine {

#ifdef ESP_PLATFORM
#include <atomic>
std::atomic<bool> g_display_paused{false};
#endif

static const char *const TAG = "fs_posix";

#ifdef ESP_PLATFORM
std::atomic<uint32_t> g_fs_write_ops{0};
std::atomic<uint64_t> g_fs_write_bytes{0};
std::atomic<uint32_t> g_fs_pause_ms_total{0};
std::atomic<uint32_t> g_fs_last_pause_ms{0};
std::atomic<uint32_t> g_fs_last_write_ms{0};
std::atomic<uint64_t> g_fs_last_write_bytes{0};

static inline uint32_t fs_now_ms() {
  return static_cast<uint32_t>(esp_timer_get_time() / 1000);
}
#endif

namespace {

class PosixStoreFs : public StoreFs {
 public:
   int last_errno() const override { return last_errno_; }
   int last_errno_ = 0;

   bool read_bytes(const std::string &path, std::string *out) override {
     ESP_LOGD(TAG, "open read %s", path.c_str());
     int fd = ::open(path.c_str(), O_RDONLY);
     if (fd < 0) {
       last_errno_ = errno;
       return false;
     }
    out->clear();
    char buf[4096];
    ssize_t n;
    bool ok = true;
    while ((n = ::read(fd, buf, sizeof(buf))) > 0)
      out->append(buf, static_cast<size_t>(n));
    if (n < 0)
      ok = false;
    ::close(fd);
    if (!ok)
      last_errno_ = errno;
    return ok;
  }

   bool write_bytes(const std::string &path, const std::string &data) override {
     ESP_LOGD(TAG, "open write %s (%u bytes)", path.c_str(), (unsigned)data.size());
#ifdef ESP_PLATFORM
     uint32_t pause_start = fs_now_ms();
     g_fs_write_ops.fetch_add(1);
     g_fs_write_bytes.fetch_add(data.size());
     g_display_paused = true;
#endif
#ifdef ESP_PLATFORM
     // Yield to the display task before the flash erase so LT8912B can
     // finish the current frame before the MSPI bus is taken by flash.
     vTaskDelay(40);
#endif
     int fd = ::open(path.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
     if (fd < 0) {
       last_errno_ = errno;
       return false;
     }
    size_t off = 0;
    bool ok = true;
    while (off < data.size()) {
      // Write in bounded chunks and yield between them. A single
      // ::write() of the whole file makes SPIFFS erase/write every block
      // internally without returning; on the P4 flash and PSRAM share
      // the MSPI bus, so that burst starves the LT8912B DPI scan-out and
      // the panel flashes blue ("no signal") for the duration.
      const size_t remaining = data.size() - off;
      const size_t chunk = remaining < 256 ? remaining : 256;
      ssize_t n = ::write(fd, data.data() + off, chunk);
      if (n <= 0) {
        ok = false;
        last_errno_ = errno;
        break;
      }
      off += static_cast<size_t>(n);
#ifdef ESP_PLATFORM
      // Yield to the display task between chunks so LT8912B DPI scan-out
      // can keep reading PSRAM while flash holds the MSPI bus. Longer
      // delays reduce blue flicker on saves at the cost of slightly slower
      // writes — acceptable for production.
      vTaskDelay(40);
#endif
    }
    if (ok) {
      // Skip fsync to avoid blocking the display loop during saves; durability
      // is best-effort (python os.fsync parity is not required on device).
#ifdef ESP_PLATFORM
      vTaskDelay(40);
#endif
    }
    ::close(fd);
#ifdef ESP_PLATFORM
    uint32_t now_ms = fs_now_ms();
    uint32_t dur = now_ms - pause_start;
    g_fs_pause_ms_total.fetch_add(dur);
    g_fs_last_pause_ms.store(dur);
    g_fs_last_write_ms.store(pause_start);
    g_fs_last_write_bytes.store(data.size());
    // Recovery delay: let the DMA scan-out catch up before unpausing LVGL.
    vTaskDelay(50);
    g_display_paused = false;
#endif
    return ok;
  }

  bool exists(const std::string &path) override {
    struct stat st {};
    return ::stat(path.c_str(), &st) == 0;
  }

   bool remove(const std::string &path) override {
     ESP_LOGD(TAG, "remove %s", path.c_str());
#ifdef ESP_PLATFORM
     g_display_paused = true;
     vTaskDelay(40);
#endif
     bool r = ::unlink(path.c_str()) == 0 || errno == ENOENT;
#ifdef ESP_PLATFORM
     vTaskDelay(40);
     g_display_paused = false;
#endif
     return r;
   }

   bool rename(const std::string &from, const std::string &to) override {
     ESP_LOGD(TAG, "rename %s -> %s", from.c_str(), to.c_str());
#ifdef ESP_PLATFORM
     g_display_paused = true;
     vTaskDelay(40);
#endif
     bool r = ::rename(from.c_str(), to.c_str()) == 0;
     if (r)
       last_errno_ = 0;
     else
       last_errno_ = errno;
#ifdef ESP_PLATFORM
     vTaskDelay(40);
     g_display_paused = false;
#endif
     return r;
   }

  bool copy(const std::string &from, const std::string &to) override {
    std::string data;
    if (!read_bytes(from, &data))
      return false;
    return write_bytes(to, data);
  }

   bool mkdir_p(const std::string &path) override {
     ESP_LOGD(TAG, "mkdir_p %s", path.c_str());
     last_errno_ = 0;
     if (path.empty())
      return false;
    std::string prefix;
    size_t i = 0;
    if (path[0] == '/') {
      prefix = "/";
      i = 1;
    }
    while (i <= path.size()) {
      size_t slash = path.find('/', i);
      if (slash == std::string::npos)
        slash = path.size();
      if (slash > i) {
        prefix += path.substr(i, slash - i);
        if (slash != path.size() || path.back() != '/') {
          struct stat st {};
          // Component already exists as a directory (e.g. mount point /flash):
          // skip mkdir and continue to the next component.
          if (::stat(prefix.c_str(), &st) == 0 && S_ISDIR(st.st_mode)) {
            i = slash + 1;
            continue;
          }
          // Try to create it; if mkdir fails, stat once more — ESP-IDF VFS
          // mount points may not report correctly via errno/EEXIST.
          if (::mkdir(prefix.c_str(), 0755) != 0) {
#ifdef ESP_PLATFORM
            g_display_paused = true;
            vTaskDelay(40);
#endif
            if (::stat(prefix.c_str(), &st) != 0 || !S_ISDIR(st.st_mode)) {
              last_errno_ = errno;
              return false;
            }
#ifdef ESP_PLATFORM
            vTaskDelay(40);
            g_display_paused = false;
#endif
          }
        }
      }
      i = slash + 1;
    }
    struct stat st {};
    if (::stat(path.c_str(), &st) != 0 || !S_ISDIR(st.st_mode)) {
      last_errno_ = errno;
      return false;
    }
    last_errno_ = 0;
    return true;
  }

  bool list_files(const std::string &dir, std::vector<std::string> *names) override {
    names->clear();
    DIR *d = ::opendir(dir.c_str());
    if (!d)
      return false;
    while (struct dirent *ent = ::readdir(d)) {
      std::string name = ent->d_name;
      if (name == "." || name == "..")
        continue;
      struct stat st {};
      if (::stat((dir + "/" + name).c_str(), &st) == 0 && S_ISREG(st.st_mode))
        names->push_back(std::move(name));
    }
    ::closedir(d);
    return true;
  }

  bool file_size(const std::string &path, uint64_t *size) override {
    struct stat st {};
    if (::stat(path.c_str(), &st) != 0)
      return false;
    *size = static_cast<uint64_t>(st.st_size);
    return true;
  }
};

}  // namespace

StoreFs *make_posix_store_fs() { return new PosixStoreFs(); }

}  // namespace curling_engine
}  // namespace esphome
