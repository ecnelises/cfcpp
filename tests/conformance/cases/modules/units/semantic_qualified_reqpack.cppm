export module semantic_qualified_reqpack;
export template<class T> struct Tag {};
export template<class T>
concept Small = sizeof(T) == 1;
export template<class... T>
concept All = (Small<Tag<T>> && ...);
