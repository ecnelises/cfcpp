/* cf-test
purpose = "A dependent class-head alignment can name a static value in another specialization."
clauses = ["dcl.align", "temp.inst", "temp.dep"]
mode = "constexpr"
*/
template<class T> struct Space { static constexpr int width = alignof(T); };
template<class T> struct alignas(Space<T>::width) Buffer { char bytes[3]; };
static_assert(alignof(Buffer<char>) == alignof(char));
static_assert(alignof(Buffer<double>) == alignof(double));
