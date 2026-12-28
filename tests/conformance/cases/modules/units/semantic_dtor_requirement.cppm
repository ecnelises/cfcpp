export module semantic_dtor_requirement;
export template<class T>
concept CanDestroy = requires(T &t) { t.~T(); };
