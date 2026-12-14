#pragma once

// Engine functions that patch 2.51 inlined everywhere (so they have no address any more), rebuilt from the 2.5 code
// with the signatures of the typedefs in Engine.hpp. EngineInlined.cpp has what each one does.

#include "Engine.hpp"

namespace Engine::Inlined {

// Resolves the engine functions these are built on; false if one is missing.
bool Load();

const void *GetRenderingMask(const void *aViewport);
void *StorageCtor(DrawerStorage *aStorage, void *aPtr);
void StorageDtor(DrawerStorage *aStorage);
void EnableOverlay(void *aBuilder, bool aOn);
void EnableTransparency(void *aBuilder, bool aOn);
void AddWorldText(void *aBuilder, const Vec4 *aPos, int32_t aDx, int32_t aDy, StringView aText, float aScale);
void AddSolidIndexedTriangles(void *aBuilder, const Span *aVertices, const Span *aIndices, bool aUnknown);
void AddArrow(void *aBuilder, const Vec4 *aFrom, const Vec4 *aTo);
Box *GetBoundingBox(Box *aResult, void *aBoxes);
void *CreateMaterialInstance(void *aOutHandle, void *const *aParent, const void *aBaseHandle);
void InvalidateRenderResource(void *aMaterial);
// red::old::RWSpinLock::AcquireShared, what red::ScopedSharedLock's ctor did.
void AcquireShared(void *aLock);

} // namespace Engine::Inlined
