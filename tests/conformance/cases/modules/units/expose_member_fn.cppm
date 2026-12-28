export module expose_member_fn;
namespace {
int secret = 7;
}
export struct Box {
  int get() const { return secret; }
};
