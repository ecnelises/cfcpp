export module semantic_result_reference;

export template <class T> auto &base_field(T &obj) { return obj.Base::value; }
