export module interop.reader;
export import interop.core;
export int read(const wire::Item &a, wire::Item b) {
  return a.value(2) + b.value(3) + wire::result;
}
