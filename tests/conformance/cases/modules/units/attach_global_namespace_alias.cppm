export module attach_global_namespace_alias;
export extern "C++" {
  namespace n {
  template<class T> using X = T *;
  }
}
