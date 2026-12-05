#include <NeoWPF/NeoWPFx.h>
#include <NeoWPF/NeoWPF.h>

#include <type_traits>

static_assert(std::is_same_v<Window, NeoWPF::UI::Window>);
