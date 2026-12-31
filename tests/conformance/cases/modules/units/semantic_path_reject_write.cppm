export module semantic_path_reject_write;

export template <class T> const auto &from(T &t) { return t.Base::n; }
