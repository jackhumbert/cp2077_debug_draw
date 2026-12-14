#include <RED4ext/RED4ext.hpp>
#include <RED4ext/Scripting/Natives/Generated/CMaterialInstance.hpp>

#include "EngineInlined.hpp"

#include <cfloat>
#include <cmath>
#include <intrin.h>

// Patch 2.51 was built with link-time code generation, which inlined these small engine functions into their
// callers, so their addresses are gone from cyberpunk2077_addresses.json. Each is rebuilt here from the 2.5 code, on
// top of engine functions that still have an address, with the same signature as the typedef in Engine.hpp.

namespace Engine::Inlined {
namespace {

// red::memory::internal::AllocateStaticPool::Invoke<red::PoolRefCount>(uint, uint, uint): an 8-byte block from
// PoolRefCount; the arguments are unused.
constexpr uint32_t kAllocateRefCount = 3269860719;
// bool red::internal::AtomicSharedStorage::InternalRelease(): drops a strong ref, frees the PoolRefCount block when
// the weak count also hits zero, true when the strong count hit zero.
constexpr uint32_t kInternalRelease = 2816742918;
// void red::memory::PoolStorageProxy<rend::PoolRenderDebug>::Free(red::memory::Block&)
constexpr uint32_t kFreeRenderDebug = 2255887388;
// const rend::DebugFilterMask& rend::DebugFilterMask::GetFilterMask(red::StringView)
constexpr uint32_t kGetFilterMask = 195893029;
// void rend::TAddSolidIndexedTriangles<Vector4, uint32>(FragmentBuilder&, const Vector4*, uint32, const uint32*,
// uint32, bool): what AddSolidIndexedTriangles forwarded its spans to
constexpr uint32_t kTAddSolidIndexedTriangles = 1285628121;
// void rend::FragmentBuilder::AddArrowHead(const Vector4& tip, Vector4 direction, float size)
constexpr uint32_t kAddArrowHead = 2495943885;
// void red::old::RWSpinLock::Acquire(): the exclusive side
constexpr uint32_t kSpinLockAcquire = 4056026290;
// void red::old::RWSpinLock::AcquireShared()
constexpr uint32_t kSpinLockAcquireShared = 1301483273;
// res::ResourceReference::ResourceReference(const THandle<CResource>&): holds the resource's path and a load token
constexpr uint32_t kResourceReferenceCtor = 2412188868;

using AllocateRefCount_t = int32_t *(*)(uint32_t, uint32_t, uint32_t);
using InternalRelease_t = bool (*)(DrawerStorage *aStorage);
struct Block {
  void *ptr;
  uint64_t size;
};
using FreeRenderDebug_t = void (*)(Block *aBlock);
using GetFilterMask_t = const void *(*)(const StringView *aName);
using TAddSolidIndexedTriangles_t = void (*)(void *aBuilder, const Vec4 *aVertices, uint32_t aVertexCount,
                                             const uint32_t *aIndices, uint32_t aIndexCount, bool aUnknown);
using AddArrowHead_t = void (*)(void *aBuilder, const Vec4 *aTip, const Vec4 *aDirection, float aSize);
using SpinLock_t = void (*)(void *aLock);
using ResourceReferenceCtor_t = void *(*)(void *aReference, const void *aHandle);

AllocateRefCount_t s_allocateRefCount = nullptr;
InternalRelease_t s_internalRelease = nullptr;
FreeRenderDebug_t s_freeRenderDebug = nullptr;
GetFilterMask_t s_getFilterMask = nullptr;
TAddSolidIndexedTriangles_t s_tAddSolidIndexedTriangles = nullptr;
AddArrowHead_t s_addArrowHead = nullptr;
SpinLock_t s_spinLockAcquire = nullptr;
SpinLock_t s_spinLockAcquireShared = nullptr;
ResourceReferenceCtor_t s_resourceReferenceCtor = nullptr;
FragmentBuilder_Flush_t s_flush = nullptr;
FragmentBuilder_AddLine_t s_addLine = nullptr;
FragmentBuilder_AddFlatText_t s_addFlatText = nullptr;

// rend::FragmentBuilder: the mode word (bit 0x1 overlay, 0x2 transparency, 0x400 world text) and the world-text
// anchor that AddFlatText reads when 0x400 is set.
constexpr size_t kBuilderMode = 0x40534;
constexpr size_t kBuilderTextAnchor = 0x518;
constexpr uint16_t kModeOverlay = 0x1;
constexpr uint16_t kModeTransparency = 0x2;
constexpr uint16_t kModeWorldText = 0x400;

// rend::EngineViewport: the debug filter name GetRenderingMask looked up.
constexpr size_t kViewportFilterName = 0x60;

// IMaterial: the render resource (an IRenderObject) and the spin lock that guards it.
constexpr size_t kMaterialRenderResource = 0x68;
constexpr size_t kMaterialLock = 0x70;
// IMaterial::baseMaterial (res::ResourceReference)
constexpr size_t kMaterialBase = 0x48;

uint16_t &Mode(void *aBuilder) {
  return *reinterpret_cast<uint16_t *>(reinterpret_cast<uint8_t *>(aBuilder) + kBuilderMode);
}

// Flushes before the mode changes, as the engine's setters do, so geometry already queued keeps its old mode.
void SetMode(void *aBuilder, uint16_t aMode) {
  if (Mode(aBuilder) != aMode) {
    s_flush(aBuilder);
    Mode(aBuilder) = aMode;
  }
}

void SetModeBit(void *aBuilder, uint16_t aBit, bool aOn) {
  SetMode(aBuilder, aOn ? (Mode(aBuilder) | aBit) : (Mode(aBuilder) & ~aBit));
}

template <typename T> T Resolve(uint32_t aHash) {
  return reinterpret_cast<T>(RED4ext::UniversalRelocBase::Resolve(aHash));
}

} // namespace

bool Load() {
  s_allocateRefCount = Resolve<AllocateRefCount_t>(kAllocateRefCount);
  s_internalRelease = Resolve<InternalRelease_t>(kInternalRelease);
  s_freeRenderDebug = Resolve<FreeRenderDebug_t>(kFreeRenderDebug);
  s_getFilterMask = Resolve<GetFilterMask_t>(kGetFilterMask);
  s_tAddSolidIndexedTriangles = Resolve<TAddSolidIndexedTriangles_t>(kTAddSolidIndexedTriangles);
  s_addArrowHead = Resolve<AddArrowHead_t>(kAddArrowHead);
  s_spinLockAcquire = Resolve<SpinLock_t>(kSpinLockAcquire);
  s_spinLockAcquireShared = Resolve<SpinLock_t>(kSpinLockAcquireShared);
  s_resourceReferenceCtor = Resolve<ResourceReferenceCtor_t>(kResourceReferenceCtor);
  s_flush = Resolve<FragmentBuilder_Flush_t>(Hash::FragmentBuilder_Flush);
  s_addLine = Resolve<FragmentBuilder_AddLine_t>(Hash::FragmentBuilder_AddLine);
  s_addFlatText = Resolve<FragmentBuilder_AddFlatText_t>(Hash::FragmentBuilder_AddFlatText);
  return s_allocateRefCount && s_internalRelease && s_freeRenderDebug && s_getFilterMask &&
         s_tAddSolidIndexedTriangles && s_addArrowHead && s_spinLockAcquire && s_spinLockAcquireShared &&
         s_resourceReferenceCtor && s_flush && s_addLine && s_addFlatText;
}

const void *GetRenderingMask(const void *aViewport) {
  // A red::String: inline text up to 0x14 bytes, else a pointer; the top two bits of the length word are flags.
  auto text = reinterpret_cast<const uint8_t *>(aViewport) + kViewportFilterName;
  const auto info = *reinterpret_cast<const uint32_t *>(text + 0x14);
  const char *data = info >= 0x40000000u ? *reinterpret_cast<const char *const *>(text)
                                         : reinterpret_cast<const char *>(text);
  StringView name{data, info & 0x3FFFFFFFu};
  return s_getFilterMask(&name);
}

void *StorageCtor(DrawerStorage *aStorage, void *aPtr) {
  aStorage->drawer = aPtr;
  aStorage->refs = s_allocateRefCount(0, 0, 0);
  aStorage->refs[0] = 1; // strong
  aStorage->refs[1] = 1; // weak
  return aStorage;
}

void StorageDtor(DrawerStorage *aStorage) {
  if (!s_internalRelease(aStorage)) {
    return;
  }
  auto drawer = aStorage->drawer;
  if (!drawer) {
    return;
  }
  using ScalarDtor_t = void (*)(void *, int32_t);
  (*reinterpret_cast<ScalarDtor_t *const *>(drawer))[0](drawer, 0);
  Block block{drawer, 0};
  s_freeRenderDebug(&block);
}

void EnableOverlay(void *aBuilder, bool aOn) { SetModeBit(aBuilder, kModeOverlay, aOn); }

void EnableTransparency(void *aBuilder, bool aOn) { SetModeBit(aBuilder, kModeTransparency, aOn); }

void AddWorldText(void *aBuilder, const Vec4 *aPos, int32_t aDx, int32_t aDy, StringView aText, float aScale) {
  auto anchor = reinterpret_cast<float *>(reinterpret_cast<uint8_t *>(aBuilder) + kBuilderTextAnchor);
  anchor[0] = aPos->x;
  anchor[1] = aPos->y;
  anchor[2] = aPos->z;
  const uint16_t old = Mode(aBuilder);
  SetMode(aBuilder, old | kModeWorldText);
  s_addFlatText(aBuilder, aDx, aDy, aText, aScale);
  SetMode(aBuilder, old);
}

void AddSolidIndexedTriangles(void *aBuilder, const Span *aVertices, const Span *aIndices, bool aUnknown) {
  auto vertices = static_cast<const Vec4 *>(aVertices->begin);
  auto indices = static_cast<const uint32_t *>(aIndices->begin);
  const auto vertexCount = static_cast<uint32_t>(static_cast<const Vec4 *>(aVertices->end) - vertices);
  const auto indexCount = static_cast<uint32_t>(static_cast<const uint32_t *>(aIndices->end) - indices);
  s_tAddSolidIndexedTriangles(aBuilder, vertices, vertexCount, indices, indexCount, aUnknown);
}

void AddArrow(void *aBuilder, const Vec4 *aFrom, const Vec4 *aTo) {
  alignas(16) Vec4 dir{aTo->x - aFrom->x, aTo->y - aFrom->y, aTo->z - aFrom->z, aTo->w - aFrom->w};
  const float lengthSq = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
  if (lengthSq < 1e-6f) {
    return;
  }
  s_addLine(aBuilder, aFrom, aTo);
  alignas(16) Vec4 tip{aFrom->x + 0.8f * dir.x, aFrom->y + 0.8f * dir.y, aFrom->z + 0.8f * dir.z,
                       aFrom->w + 0.8f * dir.w};
  s_addArrowHead(aBuilder, &tip, &dir, std::sqrt(lengthSq) * 0.2f);
}

Box *GetBoundingBox(Box *aResult, void *aBoxes) {
  auto boxes = reinterpret_cast<RED4ext::DynArray<Box> *>(aBoxes);
  Box out{{FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX, -FLT_MAX}};
  for (const auto &box : *boxes) {
    out.min = {std::fmin(out.min.x, box.min.x), std::fmin(out.min.y, box.min.y), std::fmin(out.min.z, box.min.z),
               std::fmin(out.min.w, box.min.w)};
    out.max = {std::fmax(out.max.x, box.max.x), std::fmax(out.max.y, box.max.y), std::fmax(out.max.z, box.max.z),
               std::fmax(out.max.w, box.max.w)};
  }
  *aResult = out;
  return aResult;
}

void *CreateMaterialInstance(void *aOutHandle, void *const * /*aParent*/, const void *aBaseHandle) {
  auto out = static_cast<RED4ext::Handle<RED4ext::CMaterialInstance> *>(aOutHandle);
  new (out) RED4ext::Handle<RED4ext::CMaterialInstance>();
  auto type = RED4ext::CRTTISystem::Get()->GetClass("CMaterialInstance");
  if (!type) {
    return out;
  }
  // The class's own allocator and default ctor, which leave baseMaterial empty (all zero), so constructing it again
  // in place drops nothing.
  auto instance = type->CreateInstance<RED4ext::CMaterialInstance *>(true);
  if (!instance) {
    return out;
  }
  s_resourceReferenceCtor(reinterpret_cast<uint8_t *>(instance) + kMaterialBase, aBaseHandle);
  *out = RED4ext::Handle<RED4ext::CMaterialInstance>(instance);
  return out;
}

void InvalidateRenderResource(void *aMaterial) {
  auto base = reinterpret_cast<uint8_t *>(aMaterial);
  auto lock = base + kMaterialLock;
  s_spinLockAcquire(lock);
  auto slot = reinterpret_cast<void **>(base + kMaterialRenderResource);
  auto resource = static_cast<uint8_t *>(*slot);
  *slot = nullptr;
  if (resource) {
    // IRenderObject::Release: the ref count is at +8; at zero, vfunc 1 (DestroySelfIfRefCountZero).
    if (_InterlockedExchangeAdd(reinterpret_cast<volatile long *>(resource + 8), -1) == 1) {
      using Destroy_t = void (*)(void *);
      (*reinterpret_cast<Destroy_t *const *>(resource))[1](resource);
    }
  }
  _InterlockedExchange8(reinterpret_cast<volatile char *>(lock), 0);
}

void AcquireShared(void *aLock) { s_spinLockAcquireShared(aLock); }

} // namespace Engine::Inlined
