#pragma once

#include <iostream>

class String {
public:
  String GetSubStr(int start, int end) const;
  bool IsDigit() const;
  size_t Size() const;
  int ToInt() const;
  uint64_t ToLongLong() const;
  char* ToCharPtr() const;

  String();
  String(const char* str);
  String(const char* str, int start, int end);
  String(const String& other);
  String(uint64_t num);
  char& operator[](int i) const;

  ~String();

  String& operator=(const String& other);
  bool operator==(const String& other) const;
  bool operator!=(const String& other) const;

  friend std::ostream& operator<<(std::ostream& out, const String& str);

private:
  char* str;
  size_t len;
};