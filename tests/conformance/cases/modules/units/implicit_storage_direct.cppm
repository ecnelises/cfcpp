export module implicit_storage_direct;
export int run() {
  void *p = ::operator new(8);
  ::operator delete(p);
  return 42;
}
