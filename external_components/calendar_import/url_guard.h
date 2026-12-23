#pragma once

// SSRF guard for server-side URL fetches (calendar import, league lookup).
// Pure logic: no ESP-IDF dependencies, host-testable.
// Returns true only for http:// or https:// URLs whose host is public
// (not loopback, link-local, private RFC 1918, or metadata).
inline bool url_allowed(const std::string &url) {
  std::string u = url;
  // scheme check
  if (u.rfind("http://", 0) != 0 && u.rfind("https://", 0) != 0)
    return false;
  // strip scheme
  size_t pos = u.find("://");
  std::string rest = (pos == std::string::npos) ? u : u.substr(pos + 3);
  // host is up to first '/' or end
  size_t slash = rest.find('/');
  std::string host = (slash == std::string::npos) ? rest : rest.substr(0, slash);
  // strip port
  size_t colon = host.find(':');
  if (colon != std::string::npos)
    host = host.substr(0, colon);
  if (host.empty())
    return false;
  if (host == "localhost" || host == "localhost.localdomain" ||
      host == "ip6-localhost" || host == "ip6-loopback" ||
      host == "127.0.0.1" || host == "::1")
    return false;
  // mDNS/.local names are reserved for the local link; never fetch them.
  if (host.size() > 6 && host.compare(host.size() - 6, 6, ".local") == 0)
    return false;
  if (host.rfind("127.", 0) == 0)
    return false;
  if (host.rfind("169.254.", 0) == 0)
    return false;
  if (host.rfind("10.", 0) == 0)
    return false;
  if (host.rfind("192.168.", 0) == 0)
    return false;
  // 172.16.0.0/12
  if (host.rfind("172.", 0) == 0) {
    size_t dot = host.find('.', 4);
    if (dot != std::string::npos) {
      std::string oct2 = host.substr(4, dot - 4);
      int v = 0;
      for (char c : oct2) {
        if (c < '0' || c > '9')
          return false;
        v = v * 10 + (c - '0');
      }
      if (v >= 16 && v <= 31)
        return false;
    }
  }
  if (host == "169.254.169.254")
    return false;
  return true;
}
