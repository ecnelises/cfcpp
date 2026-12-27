export module semantic_alias_mapping;
export template<class X> using Ptr = X *;
export template<class X, class Y = X *> using Forward = Y;
export template<class T, class U = T *> concept Sized = (sizeof(U) != 0);
export template<class T, int N = 4> concept Large = sizeof(T) >= N;
