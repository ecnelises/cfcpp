// The provider never reads its explicit instantiations. The client sees
// only declarations for them. The independent implicit instantiations
// of shared and Slot::member must each have one address after linking.
namespace vars {
template<class T> T shared = 1;
struct Slot {
  template<class T> static inline T member = 2;
};

#ifdef PROVIDER
template<class T> T value = 11;
template<class T, int N> T data[N] = {12, 13};
template<int... I> int sum = (0 + ... + I);
template int value<int>;
template int data<int, 2>[2];
template int sum<3, 4>;
#else
template<class T> extern T value;
template<class T, int N> extern T data[N];
template<int... I> extern int sum;
extern template int value<int>;
extern template int data<int, 2>[2];
extern template int sum<3, 4>;
#endif
} // namespace vars

#ifdef PROVIDER
int *member_address() { return &vars::Slot::member<int>; }
int *shared_address() { return &vars::shared<int>; }
#else
int *member_address();
int *shared_address();
int main() {
  int *p = shared_address();
  if (p != &vars::shared<int> || *p != 1 ||
      member_address() != &vars::Slot::member<int>)
    return 1;
  *p = 9;
  if (vars::shared<int> != 9 || vars::data<int, 2>[0] != 12)
    return 2;
  return vars::value<int> + vars::data<int, 2>[1] + vars::sum<3, 4> +
         vars::Slot::member<int> + vars::shared<int>;
}
#endif
