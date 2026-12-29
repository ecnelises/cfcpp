/* cf-test
purpose = "A qualified template name remains a valid template template argument."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual"]
mode = "run"
result = 42
*/
template<class T> struct Reader {
  int get(T &x) { return x.v; }
};

template<class T> class Box {
  int v = 42;
  template<template<class> class Q = ::Reader> struct Nested {};
};
int main() { return sizeof(Box<int>) ? 42 : 1; }
