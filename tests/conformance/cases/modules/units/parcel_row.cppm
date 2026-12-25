module;
#include <meta>
export module parcel_row;
export import parcel_api;
export struct Entry;
consteval {
  std::meta::define_aggregate(^^Entry, {
    std::meta::data_member_spec(^^int, {.name = "key"}),
    std::meta::data_member_spec(^^int, {.name = "value"})
  });
}
export template<class T = Entry> struct Indexed {
  parcel::Box<T> data;
};
