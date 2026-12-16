/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

/*
Do not include this in your project!
This is a NeoWPF internal header file.
Include the master umbrella instead via #include <NeoWPF/NeoWPF.h>
*/

#pragma once

#include <any>
#include <concepts>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <type_traits>
#include <NeoWPF/UI/Properties/TypeConverter.h>
#include <typeindex>
#include <typeinfo>
#include <unordered_map>
#include <utility>
#include <vector>

namespace NeoWPF::UI::Properties {

/*
    @summary
    Describes where a dependency property value originated.
*/
enum class PropertyValueSource {
    Default,
    Theme,
    Expression,
    Local,
    Style,
    Trigger,
    Responsive,
    Animation,
};

/*
    @summary
    Flags that describe how a dependency property affects layout and rendering.
*/
enum class PropertyFlags : std::uint32_t {
    None = 0,
    AffectsMeasure = 1 << 0,
    AffectsArrange = 1 << 1,
    AffectsRender = 1 << 2,
    Inherits = 1 << 3,
};

/*
    @summary
    Combines two property flags.
*/
inline PropertyFlags operator|(PropertyFlags left, PropertyFlags right) noexcept {
    return static_cast<PropertyFlags>(static_cast<std::underlying_type_t<PropertyFlags>>(left) |
                                      static_cast<std::underlying_type_t<PropertyFlags>>(right));
}

/*
    @summary
    Intersects two property flag sets.
*/
inline PropertyFlags operator&(PropertyFlags left, PropertyFlags right) noexcept {
    return static_cast<PropertyFlags>(static_cast<std::underlying_type_t<PropertyFlags>>(left) &
                                      static_cast<std::underlying_type_t<PropertyFlags>>(right));
}

/*
    @summary
    Appends one set of flags onto another.
*/
inline PropertyFlags& operator|=(PropertyFlags& left, PropertyFlags right) noexcept {
    left = left | right;
    return left;
}

/*
    @summary
    Checks whether a specific property flag is present.
*/
inline bool HasFlag(PropertyFlags flags, PropertyFlags test) noexcept {
    return (flags & test) != PropertyFlags::None;
}

class DependencyObject;
class DependencyPropertyRegistry;
}

namespace NeoWPF::UI::Markup::Xaml {
struct XamlPropertyBinding;
}

namespace NeoWPF::UI::Properties {

/*
    @summary
    Carries the old and new values when a dependency property changes.
*/
struct DependencyPropertyChangedEventArgs {
    const class DependencyProperty* Property;
    std::any OldValue;
    std::any NewValue;
    PropertyValueSource Source;
};

/*
    @summary
    Callback invoked after a dependency property value changes.
*/
using PropertyChangedCallback = std::function<void(DependencyObject*, const DependencyPropertyChangedEventArgs&)>;
/*
    @summary
    Callback that coerces a proposed dependency property value.
*/
using CoerceValueCallback = std::function<std::any(DependencyObject*, const std::any&)>;
/*
    @summary
    Named callback type for dependency property change notifications.
*/
using PropertyChangedCallbackFunction = PropertyChangedCallback;
/*
    @summary
    Named callback type for dependency property value coercion.
*/
using CoerceValueCallbackFunction = CoerceValueCallback;
/*
    @summary
    Parser callback that converts a XAML string into a property value.
*/
using XamlValueParser = std::function<bool(const std::string&, std::any&)>;

/*
    @summary
    Stores the default value and callbacks used by a dependency property.
*/
struct PropertyMetadata {
    std::any DefaultValue;
    PropertyChangedCallbackFunction PropertyChangedCallback;
    /*
        @summary
        Coerces a proposed value before it is committed; non-any values must match the registered type.
    */
    CoerceValueCallbackFunction CoerceValueCallback;
    PropertyFlags Flags = PropertyFlags::None;
    XamlValueParser ValueParser;
    std::shared_ptr<const TypeConverter> Converter;
};

bool ValuesEqual(const std::any& left, const std::any& right) noexcept;
bool ValuesEqual(const DependencyObject& owner,
                 const DependencyProperty& property,
                 const std::any& expectedValue);

/*
    @summary
    Compares two values stored in std::any.
*/
using AnyEqualityComparer = bool (*)(const std::any&, const std::any&);
/*
    @summary
    Registers an equality comparer for values stored in std::any.

    @param valueType
    Type of values erased into std::any.

    @param comparer
    Comparison function for the type.
*/
void RegisterAnyEqualityComparer(const std::type_index& valueType,
                                 AnyEqualityComparer comparer) noexcept;

namespace TypeTraits {
template<typename T, bool IsArray = std::is_array_v<T>>
struct IsAnyEqualityComparable : std::false_type {};

template<typename T>
struct IsAnyEqualityComparable<T, false>
    : std::bool_constant<std::equality_comparable<T>> {};
}

template<typename T>
requires TypeTraits::IsAnyEqualityComparable<T>::value
void RegisterAnyEqualityComparer() noexcept
{
    RegisterAnyEqualityComparer(std::type_index(typeid(T)), [](const std::any& left,
                                                               const std::any& right) {
        return std::any_cast<const T&>(left) == std::any_cast<const T&>(right);
    });
}

/*
    @summary
    Represents a dependency property definition registered with the property system.

    @details
    DependencyProperty describes the property name, value type, owner type, and metadata used when values are stored and propagated.
*/
class DependencyProperty {
public:
    /*
        @summary
        Creates a dependency property definition.

        @param name
        The property name.

        @param propertyType
        The CLR-like runtime type of the property values.

        @param ownerType
        The type that owns the property.

        @param metadata
        The default value and callbacks associated with the property.

        @param attachedTargetType
        The target type an attached property applies to, if this is an attached property.

        @param isAttached
        True if the property is an attached property rather than an owner-bound property.
    */
    DependencyProperty(const std::string& name,
                       const std::type_index& propertyType,
                       const std::type_index& ownerType,
                       const PropertyMetadata& metadata,
                       const std::type_index& attachedTargetType = std::type_index(typeid(void)),
                       bool isAttached = false);

    /*
        @summary
        Returns the runtime type of the property values.
    */
    const std::type_index& GetPropertyType() const noexcept;

    /*
        @summary
        Returns the type that owns the property.
    */
    const std::type_index& GetOwnerType() const noexcept;

    /*
        @summary
        Returns the metadata associated with the property.
    */
    const PropertyMetadata& GetMetadata() const noexcept;

    /*
        @summary
        Returns the property name.
    */
    const std::string& GetName() const noexcept;

    /*
        @summary
        Returns true when the property is attached to another target type.
    */
    bool IsAttached() const noexcept;

    /*
        @summary
        Returns the type this attached property applies to.
    */
    const std::type_index& GetAttachedTargetType() const noexcept;

    /*
        @summary
        Returns XAML property binding metadata for this property, if registered.

        @return
        Pointer to XamlPropertyBinding if this property has XAML binding metadata; nullptr otherwise.
    */
    const NeoWPF::UI::Markup::Xaml::XamlPropertyBinding* GetXamlBinding() const noexcept;

    /*
        @summary
        Tries to parse a XAML attribute string into the value type for this property.
    */
    bool TryParseValue(const std::string& rawValue, std::any& parsedValue) const;

    /*
        @summary
        Converts a XAML value string into a generated code expression.

        @param rawValue
        Text value to convert.

        @param expression
        Receives the generated expression.

        @returns
        True when conversion succeeds.
    */
    bool TryConvertToCode(const std::string& rawValue, std::string& expression) const;

    /*
        @summary
        Registers a dependency property for a specific owner type.

        @tparam TOwner
        The owner of the property.

        @tparam TProperty
        The property value type.

        @param name
        The name of the dependency property.

        @param metadata
        Optional default value and callback metadata.
    */
    template<typename TOwner, typename TProperty>
    static const DependencyProperty& Register(const std::string& name, const PropertyMetadata& metadata = {});

    /*
        @summary
        Registers an attached dependency property for a specific owner and target type.
    */
    template<typename TOwner, typename TTarget, typename TProperty>
    static const DependencyProperty& RegisterAttached(const std::string& name, const PropertyMetadata& metadata = {});

private:
    std::type_index m_propertyType;
    std::type_index m_ownerType;
    std::string m_name;
    PropertyMetadata m_metadata;
    std::type_index m_attachedTargetType = std::type_index(typeid(void));
    bool m_isAttached = false;
};

/*
    @summary
    Maintains the registry of dependency properties for the application.
*/
class DependencyPropertyRegistry {
public:
    /*
        @summary
        Returns the singleton registry instance.
    */
    static DependencyPropertyRegistry& Get();

    /*
        @summary
        Registers a dependency property definition in the registry.

        @param name
        The property name.

        @param propertyType
        The runtime value type for the property.

        @param ownerType
        The owner type for the property.

        @param metadata
        The metadata to associate with the property.
    */
    const DependencyProperty& RegisterProperty(const std::string& name,
                                               const std::type_index& propertyType,
                                               const std::type_index& ownerType,
                                               const PropertyMetadata& metadata);

    /*
        @summary
        Registers a dependency property for a given owner type.

        @tparam TOwner
        The owner type.

        @param name
        The property name.

        @param propertyType
        The runtime value type for the property.

        @param metadata
        The metadata to associate with the property.
    */
    template<typename TOwner>
    const DependencyProperty& RegisterProperty(const std::string& name,
                                               const std::type_index& propertyType,
                                               const PropertyMetadata& metadata);

    /*
        @summary
        Registers an attached dependency property definition.
    */
    const DependencyProperty& RegisterAttachedProperty(const std::string& name,
                                                       const std::type_index& propertyType,
                                                       const std::type_index& ownerType,
                                                       const std::type_index& attachedTargetType,
                                                       const PropertyMetadata& metadata);

    /*
        @summary
        Registers the owner type so the registry can recognize instances of it.

        @tparam TOwner
        The owner type to register.
    */
    template<typename TOwner>
    void RegisterOwnerType();

    /*
        @summary
        Finds a property by name for a specific owner type.

        @param name
        The property name to look up.

        @param ownerType
        The owner type to match.
    */
    const DependencyProperty* FindProperty(const std::string& name,
                                           const std::type_index& ownerType) const;

    /*
        @summary
        Finds a property by name for a specific object instance.

        @param name
        The property name to look up.

        @param ownerInstance
        The object instance that should own the property.
    */
    const DependencyProperty* FindProperty(const std::string& name,
                                           const DependencyObject& ownerInstance) const;

    /*
        @summary
        Finds an attached property by name for a target type and owner type.
    */
    const DependencyProperty* FindAttachedProperty(const std::string& name,
                                                  const std::type_index& targetType,
                                                  const std::type_index& ownerType) const;

    /*
        @summary
        Finds an attached property by name for a target instance and owner type.
    */
    const DependencyProperty* FindAttachedProperty(const std::string& name,
                                                  const DependencyObject& targetInstance,
                                                  const std::type_index& ownerType) const;

    /*
        @summary
        Returns the dependency properties available to an owner instance.

        @param ownerInstance
        Object whose properties are queried.
    */
    std::vector<const DependencyProperty*> GetPropertiesFor(const DependencyObject& ownerInstance) const;

private:
    std::vector<std::unique_ptr<DependencyProperty>> m_properties;
    std::unordered_map<std::type_index, std::function<bool(const DependencyObject*)>> m_ownerTypeChecks;
};

template<typename TOwner, typename TProperty>
const DependencyProperty& DependencyProperty::Register(const std::string& name, const PropertyMetadata& metadata)
{
    if constexpr (TypeTraits::IsAnyEqualityComparable<TProperty>::value) {
        RegisterAnyEqualityComparer<TProperty>();
    }
    auto& registry = DependencyPropertyRegistry::Get();
    return registry.RegisterProperty<TOwner>(name, typeid(TProperty), metadata);
}

template<typename TOwner, typename TTarget, typename TProperty>
const DependencyProperty& DependencyProperty::RegisterAttached(const std::string& name, const PropertyMetadata& metadata)
{
    auto& registry = DependencyPropertyRegistry::Get();
    registry.RegisterOwnerType<TTarget>();
    return registry.RegisterAttachedProperty(name, typeid(TProperty), typeid(TOwner), typeid(TTarget), metadata);
}

template<typename TOwner>
const DependencyProperty& DependencyPropertyRegistry::RegisterProperty(const std::string& name,
                                                                       const std::type_index& propertyType,
                                                                       const PropertyMetadata& metadata)
{
    RegisterOwnerType<TOwner>();
    return RegisterProperty(name, propertyType, typeid(TOwner), metadata);
}

template<typename TOwner>
void DependencyPropertyRegistry::RegisterOwnerType()
{
    const std::type_index ownerType = typeid(TOwner);
    if (m_ownerTypeChecks.find(ownerType) == m_ownerTypeChecks.end()) {
        m_ownerTypeChecks[ownerType] = [](const DependencyObject* object) {
            return dynamic_cast<const TOwner*>(object) != nullptr;
        };
    }
}

}
