export module semantic_string_const;

export constexpr const char *greeting = "hello";
export constexpr const char *tail = "abcdef" + 2;
export inline constexpr const char *inline_tag = "cfcpp";

export struct Label {
  const char *text;
  int code;
};

export constexpr Label item{"ok", 30};
export constexpr const char *names[2] = {"ab", "cde"};
export constexpr const char16_t *wide = u"hi";
