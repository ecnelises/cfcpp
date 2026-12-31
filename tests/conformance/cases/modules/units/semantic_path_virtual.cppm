export module semantic_path_virtual;

export template <class T> int via_base(T &obj) { return obj.Base::read({40}); }
