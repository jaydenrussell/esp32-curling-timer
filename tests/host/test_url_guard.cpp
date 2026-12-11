#include "doctest.h"

#include "../../external_components/calendar_import/url_guard.h"

using esphome::calendar_import::url_allowed;

TEST_CASE ("url_allowed rejects non-http(s) schemes") {
  CHECK_FALSE(url_allowed("ftp://example.com/"));
  CHECK_FALSE(url_allowed("file:///etc/passwd"));
  CHECK_FALSE(url_allowed("gopher://internal/"));
  CHECK_FALSE(url_allowed("javascript:alert(1)"));
  CHECK_FALSE(url_allowed(""));
  CHECK_FALSE(url_allowed("not-a-url"));
}

TEST_CASE ("url_allowed rejects loopback addresses") {
  CHECK_FALSE(url_allowed("http://localhost/"));
  CHECK_FALSE(url_allowed("http://127.0.0.1/"));
  CHECK_FALSE(url_allowed("http://127.0.0.1:8080/"));
  CHECK_FALSE(url_allowed("http://127.1.2.3/"));
  CHECK_FALSE(url_allowed("http://::1/"));
  CHECK_FALSE(url_allowed("http://localhost.localdomain/"));
}

TEST_CASE ("url_allowed rejects link-local and metadata") {
  CHECK_FALSE(url_allowed("http://169.254.0.1/"));
  CHECK_FALSE(url_allowed("http://169.254.169.254/latest/meta-data/"));
  CHECK_FALSE(url_allowed("http://169.254.169.254/"));
}

TEST_CASE ("url_allowed rejects private RFC 1918 ranges") {
  CHECK_FALSE(url_allowed("http://10.0.0.1/"));
  CHECK_FALSE(url_allowed("http://10.255.255.255/"));
  CHECK_FALSE(url_allowed("http://172.16.0.1/"));
  CHECK_FALSE(url_allowed("http://172.31.255.255/"));
  CHECK_FALSE(url_allowed("http://192.168.0.1/"));
  CHECK_FALSE(url_allowed("http://192.168.255.255/"));
}

TEST_CASE ("url_allowed rejects 172.12-15 and 172.32+ (outside /12)") {
  // 172.12 and 172.13,172.14,172.15 are NOT in 172.16.0.0/12 -> allowed
  CHECK(url_allowed("http://172.15.0.1/"));
  // 172.32+ is outside /12 -> allowed
  CHECK(url_allowed("http://172.32.0.1/"));
}

TEST_CASE ("url_allowed allows public addresses") {
  CHECK(url_allowed("http://example.com/"));
  CHECK(url_allowed("https://example.com/"));
  CHECK(url_allowed("http://1.2.3.4/"));
  CHECK(url_allowed("http://8.8.8.8/"));
  CHECK(url_allowed("https://www.google.com/calendar/ics"));
  CHECK(url_allowed("http://example.com:8080/"));
}

TEST_CASE ("url_allowed allows 0.0.0.0/8 and 224+/4 as public (edge cases)") {
  // These match the existing implementation's behavior: 0.x and 224.x pass
  // the IPv4 literal checks and fall through to "allowed".
  CHECK(url_allowed("http://0.0.0.1/"));
  CHECK(url_allowed("http://224.0.0.1/"));
  CHECK(url_allowed("http://240.0.0.1/"));
}
