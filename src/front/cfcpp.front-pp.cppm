module;
#include "front/pp.hpp"
#include "front/token.hpp"

export module cfcpp.front:pp;
export import cfcpp.base;

export namespace cf::front {
using ::cf::front::alternative;
using ::cf::front::Character;
using ::cf::front::character_literal;
using ::cf::front::decode;
using ::cf::front::header_search;
using ::cf::front::HeaderCache;
using ::cf::front::HeaderSource;
using ::cf::front::Include;
using ::cf::front::Integer;
using ::cf::front::integer_literal;
using ::cf::front::keyword;
using ::cf::front::Kind;
using ::cf::front::lex;
using ::cf::front::Macro;
using ::cf::front::MacroHistory;
using ::cf::front::MacroTable;
using ::cf::front::pp_expression;
using ::cf::front::Preprocessed;
using ::cf::front::Preprocessor;
using ::cf::front::Quoted;
using ::cf::front::render;
using ::cf::front::scan;
using ::cf::front::string_literal;
using ::cf::front::Token;
using ::cf::front::Tokens;
} // namespace cf::front
