export module semantic_reflection_signature_deleted_assign;
export template<class T> struct X {
  T v;
  X &operator=(const X &)
    requires false
  = delete;
};
