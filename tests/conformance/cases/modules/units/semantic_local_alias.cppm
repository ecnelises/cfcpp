export module semantic_local_alias;
export template<class T> using Link = typename T::entry *;
export template<class T> concept Read = requires(Link<T> p) { p->value; };
