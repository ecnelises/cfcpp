export module semantic_reflection_signature_deleted_copy;
export template<class T> struct X {
  T v;
  X() = default;
  X(const X &)
    requires false
  = delete;
};
