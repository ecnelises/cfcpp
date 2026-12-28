// Keep the dynamic object and its ownership in the provider. Query the
// primary and secondary subobjects from the other compiler or image.
#include <typeinfo>
namespace sample {
struct Left {
  virtual int first() const = 0;
};
struct Side {
  virtual int second() const = 0;
};
struct Mid : Left {
  int first() const override { return 17; }
};
struct Right : Side {
  int second() const override { return 25; }
};
struct Complete : Mid, Right {};
struct Other : Mid {};
using Callback = int (*)(Left *, Side *);
} // namespace sample

#ifdef DLL_TEST
#ifdef PROVIDER
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif
#else
#define API
#endif
extern "C" API int drive(sample::Callback);

#ifdef PROVIDER
extern "C" API int drive(sample::Callback test) {
  sample::Complete value;
  return test(&value, &value);
}
#else
namespace sample {
int inspect(Left *left, Side *side) {
  if (dynamic_cast<void *>(side) != static_cast<void *>(left))
    return 1;
  auto p = dynamic_cast<Complete *>(side);
  if (!p || static_cast<Left *>(p) != left)
    return 2;
  if (dynamic_cast<Side *>(left) != side || dynamic_cast<Left *>(side) != left)
    return 3;
  if (!dynamic_cast<Mid *>(side) || !dynamic_cast<Right *>(left))
    return 4;
  if (dynamic_cast<Other *>(side))
    return 5;
  if (typeid(*left) != typeid(Complete) || typeid(*side) == typeid(Side))
    return 6;
  if (typeid(*side) != typeid(*left))
    return 7;
  if (typeid(*side).hash_code() != typeid(Complete).hash_code())
    return 8;
  return dynamic_cast<Mid &>(*side).first() +
         dynamic_cast<Right &>(*left).second();
}
} // namespace sample
int main() { return drive(sample::inspect); }
#endif
