// Copyright Epic Games, Inc. All Rights Reserved.

#include "Subnautica2.h"
#include "Modules/ModuleManager.h"

#if WITH_EDITOR
#include "TakeoutCustomSerializers.h"
#include "UObject/Class.h"
#include "UObject/UnrealType.h"

namespace
{
	constexpr int32 SpatialCellSize = 3;

	bool Serialize_UWEWorldPopSpatialLayer(FArchive& Ar, void* Data, UScriptStruct* Struct)
	{
		FMapProperty* MapProp = CastField<FMapProperty>(Struct->FindPropertyByName(TEXT("CellMap")));
		if (MapProp == nullptr) return false;

		FScriptMapHelper MapHelper(MapProp, MapProp->ContainerPtrToValuePtr<void>(Data));

		if (Ar.IsLoading())
		{
			int32 Count = 0;
			Ar << Count;
			MapHelper.EmptyValues(Count);
			for (int32 EntryIndex = 0; EntryIndex < Count; ++EntryIndex)
			{
				int64 Key = 0;
				Ar << Key;
				uint8 CellBytes[SpatialCellSize] = {};
				Ar.Serialize(CellBytes, SpatialCellSize);

				const int32 NewIndex = MapHelper.AddDefaultValue_Invalid_NeedsRehash();
				*reinterpret_cast<int64*>(MapHelper.GetKeyPtr(NewIndex)) = Key;
				FMemory::Memcpy(MapHelper.GetValuePtr(NewIndex), CellBytes, SpatialCellSize);
			}
			MapHelper.Rehash();
		}
		else
		{
			int32 Count = MapHelper.Num();
			Ar << Count;
			for (int32 SparseIndex = 0; SparseIndex < MapHelper.GetMaxIndex(); ++SparseIndex)
			{
				if (!MapHelper.IsValidIndex(SparseIndex)) continue;
				int64 Key = *reinterpret_cast<const int64*>(MapHelper.GetKeyPtr(SparseIndex));
				Ar << Key;
				uint8 CellBytes[SpatialCellSize] = {};
				FMemory::Memcpy(CellBytes, MapHelper.GetValuePtr(SparseIndex), SpatialCellSize);
				Ar.Serialize(CellBytes, SpatialCellSize);
			}
		}
		return true;
	}

	bool SerializeRawPOD(FArchive& Ar, void* Data, UScriptStruct* Struct, int32 GameSize)
	{
		const int32 EditorSize = Struct->GetStructureSize();
		if (EditorSize == GameSize)
		{
			Ar.Serialize(Data, GameSize);
			return true;
		}

		TArray<uint8, TInlineAllocator<16>> Temp;
		Temp.SetNumZeroed(GameSize);
		const int32 Overlap = FMath::Min(EditorSize, GameSize);
		if (Ar.IsLoading())
		{
			Ar.Serialize(Temp.GetData(), GameSize);
			FMemory::Memcpy(Data, Temp.GetData(), Overlap);
		}
		else
		{
			FMemory::Memcpy(Temp.GetData(), Data, Overlap);
			Ar.Serialize(Temp.GetData(), GameSize);
		}
		return true;
	}

	bool Serialize_MercunaUsageTypes(FArchive& Ar, void* Data, UScriptStruct* Struct)
	{
		return SerializeRawPOD(Ar, Data, Struct, 4);
	}

	bool Serialize_MercunaUsageSpec(FArchive& Ar, void* Data, UScriptStruct* Struct)
	{
		return SerializeRawPOD(Ar, Data, Struct, 8);
	}

	class FSubnautica2GameModule : public FDefaultGameModuleImpl
	{
	public:
		virtual void StartupModule() override
		{
			TakeoutCustomSerializers::RegisterStructSerializer(
				TEXT("/Script/UWEWorldPopulation2.UWEWorldPopSpatialLayer"),
				&Serialize_UWEWorldPopSpatialLayer);
			TakeoutCustomSerializers::RegisterStructSerializer(
				TEXT("/Script/Mercuna.MercunaUsageTypes"),
				&Serialize_MercunaUsageTypes);
			TakeoutCustomSerializers::RegisterStructSerializer(
				TEXT("/Script/Mercuna.MercunaUsageSpec"),
				&Serialize_MercunaUsageSpec);
		}

		virtual void ShutdownModule() override
		{
			TakeoutCustomSerializers::UnregisterStructSerializer(
				TEXT("/Script/UWEWorldPopulation2.UWEWorldPopSpatialLayer"));
			TakeoutCustomSerializers::UnregisterStructSerializer(
				TEXT("/Script/Mercuna.MercunaUsageTypes"));
			TakeoutCustomSerializers::UnregisterStructSerializer(
				TEXT("/Script/Mercuna.MercunaUsageSpec"));
		}
	};
}

IMPLEMENT_PRIMARY_GAME_MODULE( FSubnautica2GameModule, Subnautica2, "Subnautica2" );
#else
IMPLEMENT_PRIMARY_GAME_MODULE( FDefaultGameModuleImpl, Subnautica2, "Subnautica2" );
#endif
