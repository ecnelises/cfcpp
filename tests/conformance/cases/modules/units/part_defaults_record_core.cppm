export module part_defaults_record:core;

export struct Box {
  int n;
};
export int get(int, Box = {2});
