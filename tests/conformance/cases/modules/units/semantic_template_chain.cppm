export module semantic_template_chain;

export template<class T> struct Cell { T value; };
export template<class T, int N> struct Row { T values[N]; };
export template<class T, template<class> class C = Cell, class U = C<T>>
struct Container { U data; };
export template<class T, int N, template<class, int I = N> class Make = Row>
using Filled = Make<T>;
export template<class T, template<class> class View = Cell> using Show = View<T>;
export template<class T> using Nested = Container<T>;
export template<class T> using Two = Filled<T, 2>;
export template<class T> using Item = Show<T>;
