export module semantic_opaque_union;
export template<class T> requires (sizeof(T) > 1) union Token;
export template<class T> concept Allowed = requires { typename Token<T>; };
export template<class T> concept Sized = requires { sizeof(Token<T>); };
