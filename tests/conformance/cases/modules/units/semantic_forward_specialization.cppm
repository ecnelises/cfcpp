export module semantic_forward_specialization;
export template<class T> struct Box;
template<> struct Box<int> { int value; };
export template<class T> concept Sized = requires { sizeof(Box<T>); };
