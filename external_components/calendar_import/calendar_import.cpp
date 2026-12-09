#include "calendar_import.h"

#include "esphome/core/application.h"
#include "esphome/core/helpers.h"

#include <esp_http_client.h>
#include <sstream>

namespace esphome {
namespace calendar_import {

static const char *const TAG = "Calendar Import";

// L2: non-throwing fixed-width integer parse. The throwing std::sto* helpers
// abort the loop task under -fno-exceptions; untrusted ICS data must never be
// able to do that. Returns 0 on any non-digit/short field.
static int parse_uint_field(const std::string &v, size_t off, size_t len) {
  if (off + len > v.size())
    return 0;
  int n = 0;
  for (size_t i = off; i < off + len; i++) {
    if (v[i] < '0' || v[i] > '9')
      return 0;
    n = n * 10 + (v[i] - '0');
  }
  return n;
}

// SSRF guard: reject non-http(s), loopback, link-local, and metadata endpoints.
static bool url_allowed_(const std::string &url) {
  std::string u = url;
  // scheme check
  if (u.rfind("http://", 0) != 0 && u.rfind("https://", 0) != 0) return false;
  // strip scheme
  size_t pos = u.find("://");
  std::string rest = (pos == std::string::npos) ? u : u.substr(pos + 3);
  // host is up to first '/' or end
  size_t slash = rest.find('/');
  std::string host = (slash == std::string::npos) ? rest : rest.substr(0, slash);
  // strip port
  size_t colon = host.find(':');
  if (colon != std::string::npos) host = host.substr(0, colon);
  if (host.empty()) return false;
  if (host == "localhost" || host == "127.0.0.1" || host == "::1") return false;
  if (host.rfind("127.", 0) == 0) return false;
  if (host.rfind("169.254.", 0) == 0) return false;
  if (host.rfind("10.", 0) == 0) return false;
  if (host.rfind("192.168.", 0) == 0) return false;
  // 172.16.0.0/12
  if (host.rfind("172.", 0) == 0) {
    size_t dot = host.find('.', 4);
    if (dot != std::string::npos) {
      std::string oct2 = host.substr(4, dot - 4);
      int v = 0;
      for (char c : oct2) { if (c < '0' || c > '9') return true; v = v * 10 + (c - '0'); }
      if (v >= 16 && v <= 31) return false;
    }
  }
  if (host == "169.254.169.254") return false;
  return true;
}

void CalendarImport::setup() {}
void CalendarImport::dump_config() {
  ESP_LOGCONFIG(TAG, "Calendar Import:");
  ESP_LOGCONFIG(TAG, "  URL: %s", url_.c_str());
}

std::string CalendarImport::fetch_ics_() {
  std::string body;
  if (!url_allowed_(url_)) {
    ESP_LOGW(TAG, "calendar URL rejected by SSRF guard: %s", url_.c_str());
    return body;
  }
  static constexpr size_t MAX_BODY = 1024 * 1024; // 1 MB cap
  esp_http_client_config_t config = {};
  config.url = url_.c_str();
  config.timeout_ms = 15000;
  esp_http_client_handle_t client = esp_http_client_init(&config);
  if (!client) return body;
  esp_http_client_set_method(client, HTTP_METHOD_GET);
  if (esp_http_client_open(client, 0) == ESP_OK) {
    int content_length = esp_http_client_fetch_headers(client);
    (void)content_length;
    char buffer[1024];
    int read_len;
    while ((read_len = esp_http_client_read(client, buffer, sizeof(buffer))) > 0) {
      if (body.size() + (size_t)read_len > MAX_BODY) {
        ESP_LOGW(TAG, "ICS body exceeds %u bytes, aborting", (unsigned)MAX_BODY);
        body.clear();
        break;
      }
      body.append(buffer, read_len);
    }
  }
  esp_http_client_close(client);
  esp_http_client_cleanup(client);
  return body;
}

std::string CalendarImport::get_field_(const std::string &block, const std::string &key) {
  size_t pos = 0;
  while ((pos = block.find(key, pos)) != std::string::npos) {
    if (pos == 0 || block[pos - 1] == '\n' || block[pos - 1] == '\r') {
      size_t line_end = block.find('\n', pos);
      if (line_end == std::string::npos) line_end = block.size();
      std::string line = block.substr(pos, line_end - pos);
      size_t colon = line.find(':');
      if (colon != std::string::npos) {
        return unescape_(line.substr(colon + 1));
      }
    }
    pos++;
  }
  return "";
}

std::string CalendarImport::unescape_(const std::string &v) {
  std::string out;
  for (size_t i = 0; i < v.size(); i++) {
    if (v[i] == '\\' && i + 1 < v.size()) {
      char c = v[i + 1];
      if (c == 'n' || c == 'N') { out += '\n'; i++; continue; }
      if (c == ',' || c == ';' || c == '\\') { out += c; i++; continue; }
    }
    out += v[i];
  }
  while (!out.empty() && (out.back() == '\r' || out.back() == ' ')) out.pop_back();
  return out;
}

std::time_t CalendarImport::parse_dt_(const std::string &value) {
  std::string v = value;
  std::tm tm = {};
  if (v.size() >= 15 && v[8] == 'T') {
    tm.tm_year = parse_uint_field(v, 0, 4) - 1900;
    tm.tm_mon = parse_uint_field(v, 4, 2) - 1;
    tm.tm_mday = parse_uint_field(v, 6, 2);
    tm.tm_hour = parse_uint_field(v, 9, 2);
    tm.tm_min = parse_uint_field(v, 11, 2);
    tm.tm_sec = parse_uint_field(v, 13, 2);
  } else if (v.size() >= 8) {
    tm.tm_year = parse_uint_field(v, 0, 4) - 1900;
    tm.tm_mon = parse_uint_field(v, 4, 2) - 1;
    tm.tm_mday = parse_uint_field(v, 6, 2);
  }
  std::time_t t = std::mktime(&tm);
  if (!v.empty() && v.back() == 'Z') {
  }
  return t;
}

std::vector<CalendarEvent> CalendarImport::parse_ics_(const std::string &ics) {
  std::vector<CalendarEvent> events;
  static constexpr size_t MAX_EVENTS = 500;
  size_t pos = 0;
  while (events.size() < MAX_EVENTS) {
    size_t start = ics.find("BEGIN:VEVENT", pos);
    if (start == std::string::npos) break;
    size_t end = ics.find("END:VEVENT", start);
    if (end == std::string::npos) break;
    std::string block = ics.substr(start, end - start);
    CalendarEvent ev;
    std::string dtstart = get_field_(block, "DTSTART");
    std::string dtend = get_field_(block, "DTEND");
    ev.start = parse_dt_(dtstart);
    ev.end = parse_dt_(dtend);
    ev.summary = get_field_(block, "SUMMARY");
    ev.description = get_field_(block, "DESCRIPTION");
    ev.location = get_field_(block, "LOCATION");
    size_t vspos = ev.summary.find(" vs ");
    if (vspos != std::string::npos) {
      ev.team_a = ev.summary.substr(0, vspos);
      ev.team_b = ev.summary.substr(vspos + 4);
    } else {
      ev.team_a = ev.summary;
    }
    for (char c : ev.location) {
      if (isdigit((unsigned char)c)) { ev.sheet = c - '0'; break; }
    }
    events.push_back(ev);
    pos = end + 10;
  }
  return events;
}

std::vector<CalendarEvent> CalendarImport::fetch_and_parse() {
  std::string ics = fetch_ics_();
  return parse_ics_(ics);
}

}  // namespace calendar_import
}  // namespace esphome
EOF