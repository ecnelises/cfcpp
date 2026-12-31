export module semantic_path_reject_foreign;

export template <class T>
concept HasValue = requires(T t) { t.Tag::value; };
