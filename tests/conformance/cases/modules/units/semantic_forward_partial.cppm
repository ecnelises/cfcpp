export module semantic_forward_partial;
export template<class T> struct Box { T value; };
template<class T> struct Box<T *>;
export template<class T> concept Sized = requires { sizeof(Box<T>); };
