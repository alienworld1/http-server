#ifndef HTTP_PARSER_H
#define HTTP_PARSER_H

class HttpParser {
  constexpr static size_t BUFFER_SIZE = 8192;

public:
  void parse(const char *data, size_t length);

private:
  char m_buffer[BUFFER_SIZE]{};
};

#endif // !HTTP_PARSER_H
