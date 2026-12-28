export module semantic_template_failure;
export template<class T> using Ref = T &;
export template<class T> concept Referable = requires { typename Ref<T>; };
export template<class T> requires Referable<T>
constexpr int choose() { return 42; }
