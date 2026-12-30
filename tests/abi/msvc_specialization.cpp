// The definition may be in either toolchain's object. The specialization
// declaration must leave storage to the provider and retain the class name
// in the decorated symbol even when spelled through an alias.
namespace api {
template<class T> struct Store {
  static int value;
  static int read();
  struct Result {
    int get() const;
  };
};
using Instance = Store<int>;
template<> int Instance::value;
template<> int Instance::read();
template<> int Instance::Result::get() const;
#ifdef PROVIDER
template<> int Instance::value = 40;
template<> int Instance::read() { return value; }
template<> int Instance::Result::get() const { return value + 1; }
int *address() { return &Instance::value; }
#else
int *address();
#endif
} // namespace api
#ifndef PROVIDER
int main() {
  using Client = api::Store<int>;
  if (api::address() != &Client::value || Client::read() != 40)
    return 1;
  ++Client::value;
  return Client::Result{}.get();
}
#endif
