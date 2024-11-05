#pragma once

#include <iostream>

class String {
public:
  String GetSubStr(int32_t start, int32_t end) const;
  bool IsDigit() const;
  size_t Size() const;
  int32_t ToInt() const;
  uint64_t ToLongLong() const;
  char* ToCharPtr() const;

  String();
  String(uint64_t num);
  String(const char* str);
  String(const char* str, int32_t start, int32_t end);
  String(const String& other);
  char& operator[](int32_t i) const;

  ~String();

  String operator+(const String& rhs);
  String& operator=(const String& other);
  bool operator==(const String& other) const;
  bool operator!=(const String& other) const;

  friend std::ostream& operator<<(std::ostream& out, const String& str);

private:
  char* str;
  size_t len;
};
