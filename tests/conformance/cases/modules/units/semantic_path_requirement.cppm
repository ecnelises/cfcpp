export module semantic_path_requirement;

export template <class T>
concept HasValue = requires(T t) { t.Tag::value; };
