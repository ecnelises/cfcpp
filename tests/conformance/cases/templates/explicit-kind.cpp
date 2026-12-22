/* cf-test
purpose = "A type and a constant argument select different function template overloads."
clauses = ["temp.arg.explicit"]
mode = "constexpr"
*/
template<class T> constexpr int token() { return sizeof(T); }
template<int I> constexpr int token() { return I; }
static_assert(token<int>() == sizeof(int));
static_assert(token<42>() == 42);
