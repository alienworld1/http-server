#include <cstddef>
#include <cstring>
#include <iostream>
#include <print>

#include "../include/http-parser.h"
#include "../include/http-request.h"

HttpRequest::RequestMethod parseMethod(const char *methodStr) {
  if (std::strcmp(methodStr, "GET") == 0) {
    return HttpRequest::GET;
  } else if (std::strcmp(methodStr, "POST") == 0) {
    return HttpRequest::POST;
  } else if (std::strcmp(methodStr, "PUT") == 0) {
    return HttpRequest::PUT;
  } else if (std::strcmp(methodStr, "DELETE") == 0) {
    return HttpRequest::DELETE;
  } else {
    return HttpRequest::UNKNOWN;
  }
}

void HttpParser::parse(const char *data, std::size_t length) {
  if (length > HttpParser::BUFFER_SIZE) {
    length = HttpParser::BUFFER_SIZE;
  }

  constexpr const char *endOfLine = "\r\n";
  const char *pos = std::strstr(data, endOfLine);
  if (!pos) {
    std::println("Invalid HTTP request: no end of line found");
    return;
  }

  auto lineLength{static_cast<std::size_t>(pos - data)};

  HttpRequest request{};

  // supported methods - GET and POST for now

  for (std::size_t i = 0; i < lineLength; ++i) {
    m_buffer[i] = data[i];
    if (data[i] == ' ') {
      m_buffer[i] = '\0';
      request.method = parseMethod(m_buffer);
      std::println("Parsed method: {}", m_buffer);

      if (request.method == HttpRequest::UNKNOWN) {
        std::println(std::cerr, "Unsupported HTTP method: {}", m_buffer);
        return;
      }

      // Move to the path
      data += i + 1;
      lineLength -= i + 1;
      break;
    }
  }

  std::println("Parsed line: {}", m_buffer);
}