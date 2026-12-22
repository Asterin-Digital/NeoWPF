/*
Apache 2.0 License — Copyright (c) 2026 Asterin Digital
See LICENSE file in the project root for full license text.
*/

#pragma once

#include <NeoLint/Core/IRule.h>

namespace neolint
{
class MethodNameLengthRule final : public IRule
{
public:
    /*
        @internal
    */
    std::string_view Id() const noexcept override;

    /*
        @internal
    */
    std::string_view Description() const noexcept override;

    /*
        @internal
    */
    RuleSeverity DefaultSeverity() const noexcept override;

    /*
        @internal
    */
    void RegisterMatchers(
        clang::ast_matchers::MatchFinder& finder,
        clang::ast_matchers::MatchFinder::MatchCallback& callback) override;

    /*
        @internal
    */
    void OnMatch(const clang::ast_matchers::MatchFinder::MatchResult& result,
                 RuleContext& context) override;
};
}
