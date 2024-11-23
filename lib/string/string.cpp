#include "string.h"

#include <iostream>

bool String::IsDigit() const {
  for (int32_t i = 0; i < len; i++) {
    if (this->str[i] < '0' || this->str[i] > '9') {
      return false;
    }
  }
  return true;
}

size_t String::Size() const {
  return this->len; 
}

int32_t String::ToInt() const {
  return atoi(this->str);
}

uint64_t String::ToLongLong() const {
  return atoll(this->str);
}

char* String::ToCharPtr() const {
  return this->str;
}

String String::GetSubStr(int32_t start, int32_t end) const {
  if (start < 0 || end < 0) {
    return String();
  }
  if (start >= this->len || end > this->len) {
    return String();
  }
  return String(this->str, start, end);
}

String::String() {
  this->str = nullptr;
  this->len = 0;
}

String::String(uint64_t num) {
  char num_str[20];
  int i = 0;
  while (num > 0) {
    num_str[i++] = (char)((int)'0' + (num % 10));
    num /= 10;
  }
  num_str[i] = '\0';
  this->len = i;
  this->str = new char[this->len + 1];
  int j = 0;
  for (int k = i - 1; k >= 0; k--) {
    this->str[j] = num_str[k];
    j++;
  }
  this->str[this->len] = '\0';
}

String::String(const char* str) {
  this->len = strlen(str);
  this->str = new char[this->len + 1];
  for (int32_t i = 0; i < this->len; i++) {
    this->str[i] = str[i];
  }
  this->str[this->len] = '\0';
}

String::String(const char* str, int32_t start, int32_t end) {
  this->len = end - start;
  this->str = new char[this->len + 1];
  for (int32_t i = 0; i < this->len; i++) {
    this->str[i] = str[start + i];
  }
  this->str[this->len] = '\0';
}

String::String(const String& other) {
  this->len = strlen(other.str);
  this->str = new char[this->len + 1];
  for (int32_t i = 0; i < this->len; i++) {
    this->str[i] = other.str[i];
  }
  this->str[this->len] = '\0';
}

char& String::operator[](int32_t i) const {
  return this->str[i];
}

String::~String() {
  delete[] this->str;
}

String& String::operator=(const String& other) {
  if (this->str != nullptr) {
    delete[] str;
  }
  this->len = strlen(other.str);
  this->str = new char[this->len + 1];
  for (int32_t i = 0; i < this->len; i++) {
    this->str[i] = other.str[i];
  }
  this->str[this->len] = '\0';
  return *this;
}

bool String::operator==(const String& other) const {
  if (this->len != other.len) {
    return false;
  }
  for (int32_t i = 0; i < this->len; i++) {
    if (this->str[i] != other.str[i]) {
      return false;
    }
  }
  return true;
}

bool String::operator!=(const String& other) const {
  return !(this->operator==(other));
}

std::ostream& operator<<(std::ostream& out, const String& str) {
  if (str.len == 0) {
    out << "";
  } else {
    out << str.str;
  }
  return out;
}

String String::operator+(const String& rhs) {
  String result;
  result.len = len + rhs.len;
  result.str = new char[result.len + 1];
  result.str[result.len] = '\0';
  for (int i = 0; i < len; i++) {
    result[i] = str[i];
  }
  for (int i = 0; i < rhs.len; i++) {
    result[len + i] = rhs[i];
  }
  return result;
}
