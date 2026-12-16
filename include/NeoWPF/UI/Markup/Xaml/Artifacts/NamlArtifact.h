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

#include <NeoNaml/NamlArtifact.h>

namespace NeoWPF::UI::Markup::Xaml {

using NamlValueKind = NeoNaml::NamlValueKind;
using NamlValue = NeoNaml::NamlValue;
using NamlObjectRecord = NeoNaml::NamlObjectRecord;
using NamlPropertyRecord = NeoNaml::NamlPropertyRecord;
using NamlChildRecord = NeoNaml::NamlChildRecord;
using NamlBindingRecord = NeoNaml::NamlBindingRecord;
using NamlLocaleReferenceRecord = NeoNaml::NamlLocaleReferenceRecord;
using NamlLocaleTableRecord = NeoNaml::NamlLocaleTableRecord;
using NamlLocaleStringRecord = NeoNaml::NamlLocaleStringRecord;
using NamlArtifact = NeoNaml::NamlArtifact;
using NeoNaml::DeserializeNaml;
using NeoNaml::SerializeNaml;

}
