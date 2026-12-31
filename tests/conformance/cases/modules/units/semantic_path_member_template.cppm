export module semantic_path_member_template;

export template <class T> constexpr int read(T *obj) {
  return obj->Base::template offset<2>(40);
}
