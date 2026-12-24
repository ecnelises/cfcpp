int destroyed = 0;
struct Guard {
  ~Guard() { ++destroyed; }
};
int main() {
  int data[]{42};
  for (auto value : (Guard{}, data))
    return destroyed;
  return 2;
}
