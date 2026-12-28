export module semantic_expand_order;
export template<class U>
concept Good = sizeof(U) > 0;
export template<class...> struct Box {};

export template<class... U> using Alias = Box<U *...>;
