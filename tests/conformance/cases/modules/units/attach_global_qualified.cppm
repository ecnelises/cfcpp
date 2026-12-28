export module attach_global_qualified;
export extern "C++" {
  namespace ns {
  template<class T> struct A;
  }
}
