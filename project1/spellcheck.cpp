#include "spellcheck.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <numeric>
#include <ranges>
#include <set>
#include <vector>

template <typename Iterator, typename UnaryPred>
std::vector<Iterator> find_all(Iterator begin, Iterator end, UnaryPred pred);

Corpus tokenize(std::string& source) {
  Corpus corpus;

  auto startToken = source.begin();

  auto tokenBoundaries =
      find_all(source.begin(), source.end(), [](char x) { return std::isspace(x); });

  std::transform(tokenBoundaries.begin() + 1, tokenBoundaries.end(),
                 std::inserter(corpus, corpus.end()), [&source, &startToken](auto x) {
                   Token t(source, startToken, x);
                   startToken = x + 1;
                   return t;
                 });

  std::erase_if(corpus, [](Token tok) { return tok.content == ""; });

  return corpus;
}

std::set<Misspelling> spellcheck(const Corpus& source, const Dictionary& dictionary) {
  namespace rv = std::ranges::views;
  // auto view = source
  return source
    | rv::filter([&dictionary](Token tok) { return !dictionary.contains(tok.content); })
    | rv::transform([&dictionary](Token tok) {
        Misspelling m{tok};
        auto suggestionsView = dictionary
        | rv::filter([&tok](std::string str) { return levenshtein(str, tok.content) == 1; });

        m.suggestions = std::set<std::string>(suggestionsView.begin(), suggestionsView.end());
        return m;
      })
    | rv::filter([](Misspelling miss){ return miss.suggestions.size() > 0; })
    | std::ranges::to<std::set<Misspelling>>();
};

/* Helper methods */

#include "utils.cpp"
