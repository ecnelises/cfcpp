#include <meta>
using namespace std::meta;
template<class T> struct Box { T value; };
consteval {
  define_aggregate(^^Box<int>,
                   {data_member_spec(^^int, {.name = "value"})});
}
