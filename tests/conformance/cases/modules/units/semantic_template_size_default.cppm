export module semantic_template_size_default;
export template<class T, class U = short> struct Box { U member; };
export template<class T, template<class X, class Y = X *> class C = Box>
concept Valid = sizeof(C<T>) == sizeof(T *);
export template<class T> requires Valid<T>
constexpr int choose() { return 42; }
