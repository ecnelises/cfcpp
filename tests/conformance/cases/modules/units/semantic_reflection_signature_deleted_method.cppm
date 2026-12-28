export module semantic_reflection_signature_deleted_method;
export template<class T> struct X {
  T v;
  void f(T) = delete;
};
