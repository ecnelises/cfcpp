export module semantic_concept_class_head;
export template<class T, class U = short> struct Box { U field; };
export template<class T> concept Fits = sizeof(T) > sizeof(short);
export template<class T, template<class X, class U = X *> class C = Box>
concept Via = Fits<C<T>>;
export template<class T> requires Via<T>
constexpr int select(T) { return 1; }
export template<class T> requires (Fits<Box<T, T *>> && sizeof(T) > 0)
constexpr int select(T) { return 42; }
