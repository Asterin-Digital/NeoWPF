/*
Apache 2.0 License — Copyright (c) 2026 Asterin Digital
See LICENSE file in the project root for full license text.
*/

#pragma once

#include <clang/AST/DeclCXX.h>

#include <string>

namespace neolint
{
/*
    @internal
*/
inline bool IsDependencyPropertyAccessor(const clang::CXXMethodDecl& method)
{
    const auto name = method.getNameAsString();
    if (!method.isStatic() || !name.ends_with("Property")) return false;

    const auto returnType = method.getReturnType().getNonReferenceType();
    const auto* returnRecord = returnType->getAsCXXRecordDecl();
    return returnRecord && returnRecord->getName() == "DependencyProperty";
}
}
