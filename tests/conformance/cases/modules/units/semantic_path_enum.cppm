export module semantic_path_enum;

export template <class T> constexpr int mode(T *obj) {
  return obj->Base::Kind::active;
}
