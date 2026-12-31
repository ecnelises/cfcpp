export module semantic_result_slot;

export template <class T> auto *&slot(T &obj) { return obj.ptr; }
