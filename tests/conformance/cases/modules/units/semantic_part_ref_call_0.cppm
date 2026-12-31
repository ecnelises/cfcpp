export module semantic_part_ref_call:core;

export int n = 40;
export int &source() { return n; }
export int step(int &v = source());
