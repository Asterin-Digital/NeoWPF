# NeoWPF API Rules

These rules cover public headers in `include/NeoWPF` and APIs used by apps, custom controls, XAML, and extensions.

## Names

Types and methods use `PascalCase`. Parameters and locals use `camelCase`.

Use names that say what they do. Don't put `Impl`, `Internal`, `Raw`, or `Data` in public names unless it's part of the API. Use established abbreviations like `Xaml`, `Uri`, `ARGB`, and `UI`.

Method names must be 29 characters or fewer, applies to include/ and src/

## Get and Set

Use `Get` and `Set` for properties:

```cpp
Color GetBackgroundColor() const noexcept;
void SetBackgroundColor(Color color) noexcept;
```

Use predicates for booleans:

```cpp
bool IsEnabled() const noexcept;
bool CanFocus() const noexcept;
bool HasItems() const noexcept;
```

Name actions after what they do:

```cpp
void ClearItems();
void AddItem(std::shared_ptr<FrameworkElement> item);
bool Focus() noexcept;
```

Don't add multiple accessor pairs for the same property. `GetValue()` is for reading through a property descriptor, not a replacement for normal property names.

## Return Types

Return cheap values by value. Use `const&` when the referenced object has a stable lifetime, and `std::optional` or nullable pointers when a value can be absent.

Use `std::shared_ptr` for shared ownership, `std::unique_ptr` for exclusive ownership, and raw pointers for non-owning links.

`const` methods shouldn't change state a caller can see. Use `[[nodiscard]]` when ignoring the result is usually a bug. Use `noexcept` only when the operation can't throw.

## Dependency Properties

Keep a property's value in its dependency property. `GetText()` and `SetText()` must stay in sync with `TextProperty()`. Don't keep a second copy.

Binding, localization, animation, and styles should use the dependency-property system. Convenience APIs can forward to the main API, but should behave the same.

## Framework Methods

Keep this inheritance structure:

`Visual -> UIElement -> FrameworkElement`

`On...` methods are framework hooks, not app methods. `Measure`, `Arrange`, and `BuildRenderCommands` are framework pipeline operations. Keep framework-only methods protected or internal where possible.

Don't make a control depend on a deeper control just for convenience. Use composition when that fits the existing pattern.

## Examples of API Names

- Read/write a property: `GetName()` / `SetName(value)`
- Boolean property: `IsName()`, `HasName()`, or `CanName()`
- Add/remove: `AddItem()` / `RemoveItem()`
- Remove all: `ClearItems()`
- Lookup: `FindName()` / `TryGetName()`
- Register: `RegisterName()`
- Event subscription: `AddNameHandler()` / `RemoveNameHandler()`
- Lifecycle hook: `OnName()`
- Conversion: `Convert...()` / `TryConvert...()`
- Builder configuration: `WithName(value)`
- Property handle: `NameProperty()`
- Attached property: `GetName(target)`, `SetName(target, value)`, `NameProperty()`

Use `Try...` when failure is an expected result. Use `With...` to configure a builder, not to change a live control.

## Properties

A normal public property should have:

1. `GetName()` / `SetName()`
2. `NameProperty()`
3. XAML metadata/conversion
4. Change notification and any required invalidation

Use the same name for all parts. Use `RegisterAttached` only when a property is meant to be set on another target type. Keep defaults, converters, callbacks, and property handles consistent.

Use `double` for logical layout geometry and integers for indices, counts, spans, and other discrete values. Don't add `Get...Value()` just to expose backing storage.

## Events and Commands

Events report something that happened:

```cpp
Click
Loaded
SelectionChanged
```

Commands perform an action:

```cpp
CanExecute
Execute
```

Property notifications report changed state. Make every event subscription removable. Don't use the address of a temporary or copied function object as the handle; use a subscription token or connection when needed.

Keep `Raise...` methods framework-owned. Don't expose a public raiser unless app code is meant to raise the event.

## Collections

Use the usual C++ collection names:

```cpp
size()
empty()
Add()
Remove()
Clear()
```

Don't expose both `size()` and `GetCount()` without a reason. `SetItems()` replaces the collection, and `AddItem()` adds one item.

Use `std::span`, iterators, or another range for bulk input that doesn't transfer ownership. Make it clear whether `GetItems()` returns source items, generated containers, or a snapshot. Don't expose mutable internal storage through misleading accessors.

## Overloads and Defaults

Add overloads only when they're still the same operation. Don't add one just to take a pointer instead of a reference, or a different string type. Prefer strongly typed APIs over `std::any` or variadic APIs.

Choose safe defaults. Don't use `0`, `nullptr`, or an empty string as a hidden mode switch. Use names like `TryGet...` or `GetOrCreate...` when a lookup can fail.

## Who Uses Each API

Decide who a public declaration is for:

- **Application API:** stable and meant for app code.
- **Extension API:** for custom controls and framework extensions.
- **Framework API:** used by the framework and its subclasses.
- **Implementation API:** not part of the public contract.

Don't expose implementation APIs just because generated XAML or registration code needs them. Add a small extension API for that code instead.
