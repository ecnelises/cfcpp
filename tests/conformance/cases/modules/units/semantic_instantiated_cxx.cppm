export module semantic_instantiated_cxx;
export extern "C++" {
  template<class T> T twice(T n) { return n + n; }
  template int twice<int>(int);
}
