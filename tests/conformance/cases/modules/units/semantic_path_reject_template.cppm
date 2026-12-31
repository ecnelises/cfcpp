export module semantic_path_reject_template;

export template <class T>
concept CanRead = requires(T t) { t.Base::template read<int>(); };
