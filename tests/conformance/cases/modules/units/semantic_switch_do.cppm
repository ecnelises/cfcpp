export module semantic_switch_do;

export enum class Kind { Zero, One, Two, Three };

export template <class T> constexpr T do_sum_odd(T n) {
  T i = 0;
  T s = 0;
  do {
    ++i;
    if (i > n)
      break;
    if (i % 2 == 0)
      continue;
    s += i;
  } while (i < 100);
  return s;
}

export template <class T> constexpr T classify(int x) {
  T out = 0;
  switch (x) {
  case 0:
    return 10;
  case 1:
  case 2:
    out = 7;
    break;
  default:
    out = 3;
    break;
  }
  return out;
}

export template <class T> constexpr T enum_score(Kind k) {
  switch (k) {
  case Kind::Zero:
    return 0;
  case Kind::One:
    return 5;
  case Kind::Two:
    return 7;
  default:
    return 1;
  }
  return 0;
}

export template <class T> constexpr T loop_switch(int n) {
  T total = 0;
  for (int i = 0; i < n; ++i) {
    switch (i) {
    case 1:
      continue;
    case 2:
      total += 4;
      break;
    default:
      total += 1;
      break;
    }
  }
  return total;
}
