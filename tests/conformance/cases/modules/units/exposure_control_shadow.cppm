export module exposure_control_shadow;
static int x = 0;
export template<class T> int value(T a) {
  int total = 0;
  if (int x = a; x > 0)
    total += x;
  else
    total -= x;
  for (int x = 0; x < 2; ++x)
    total += x;
  int elements[][2] = {{20, 1}};
  for (auto [x, y] : elements)
    total += x + y;
  return total;
}
