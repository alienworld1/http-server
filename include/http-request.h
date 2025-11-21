#ifndef HTTP_REQUEST_H
#define HTTP_REQUEST_H

#include <string>
#include <unordered_map>

struct HttpRequest {
  enum RequestMethod { GET, POST, PUT, DELETE, UNKNOWN };

  RequestMethod method{};
  std::string path{};
  std::string version{};
  std::unordered_map<std::string, std::string> headers{};
  std::string body{};
};

#endif // !HTTP_REQUEST_H
