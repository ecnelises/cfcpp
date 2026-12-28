export module semantic_template_incomplete;
export template<class T> struct Box;
export template<class T> concept Names = requires { typename Box<T>; };
export template<class T> concept Sized = requires { sizeof(Box<T>); };
