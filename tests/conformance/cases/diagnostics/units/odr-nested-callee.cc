namespace A { template<class T = int> using Select = int; }
namespace B { template<class T = int> using Select = int; }
using B::Select;
template<class T = Select<>> struct Outer;
inline int check() { return sizeof(Outer<>*); }
