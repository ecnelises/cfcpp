export module semantic_template_binding;

export namespace provider {
template<class T> struct Slot { T value; };
template<class T> using Indirect = T *;
}
export template<class T, template<class> class Slot = provider::Slot>
using Wrap = Slot<T>;
export template<class T, template<class> class View = provider::Indirect>
using Pointer = View<T>;
export template<class T, template<class> class Store = provider::Slot>
struct Table { Store<T> row; };
export template<class T> using DefaultTable = Table<T>;
