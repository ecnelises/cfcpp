export module semantic_memberid_requirement;
export template<class T>
concept HasRead = requires(T &x) { x.template get<int>(); };
