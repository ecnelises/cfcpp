export module template_aggregate_init;

export enum Scale { Two = 2, Three = 3 };
export int base_offset = 4;
export int adjust(int x) { return x + base_offset; }

export struct Pair {
  int first;
  int second;
};

export template <int N = 6> struct Pack {
  int lead = N;
  int arr[3] = {N, this->lead + Scale::Two, adjust(N)};
  int direct[2]{lead + 1, base_offset};
  Pair nested = {lead, adjust(lead)};
  Pair zeroed = {};
};
