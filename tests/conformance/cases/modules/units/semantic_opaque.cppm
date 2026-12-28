export module semantic_opaque;
export template<class T, class U = T *> class Node;
export using Handle = Node<int> *;
export template<class T> using Ptr = Node<T, T *> *;
export template<class T> constexpr bool is_null(Ptr<T> x) { return x == nullptr; }
