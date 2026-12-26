export module semantic_if_consteval;

export consteval int consteval_scale(int x) { return x * 10; }

export template <class T> constexpr int eval_kind(T x) {
  if consteval {
    return consteval_scale(int(x));
  } else {
    return int(x) + 1;
  }
}

export template <class T> constexpr int eval_not_consteval(T x) {
  if !consteval {
    return int(x) + 2;
  }
  return consteval_scale(int(x)) + 5;
}

export template <class T> struct EvalBox {
  T base;
  constexpr int compute(int d) const {
    int acc = int(base) + d;
    if consteval {
      acc += 100;
    }
    if !consteval {
      acc += 3;
    }
    return acc;
  }
  constexpr int pick() const {
    if consteval {
      return consteval_scale(int(base));
    } else {
      return int(base) + 7;
    }
  }
};
