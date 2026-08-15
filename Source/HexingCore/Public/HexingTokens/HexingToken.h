// written by @julia.hx - published under MIT license

#pragma once

#include <UObject/NoExportTypes.h>
#include <Misc/Guid.h>
#include <Kismet/KismetSystemLibrary.h>
#include "HexingToken.generated.h"

UCLASS(BlueprintType)
class HEXINGCORE_API UHexingToken : public UObject
{
	GENERATED_BODY()

public:
	inline bool operator== (const UHexingToken& Other) const
	{
		return InternalID == Other.InternalID;
	}

	FString GetTokenName() const
	{
		return Name == "HexingToken" ? UKismetSystemLibrary::GetDisplayName(this) : Name.ToString();
	}
	FString GetDescription() const { return Description.ToString(); }

	// Bind this Token to passed UObject.
	// While bound, only that Object can set values on this Token.
	UFUNCTION(BlueprintCallable)
	bool Bind(UObject* Object)
	{
		if (!IsBound() && IsValid(Object))
		{
			BoundObject = Object;
			return true;
		}
		return false;
	}

	// Unbind this Token.
	UFUNCTION(BlueprintCallable)
	void Unbind() { BoundObject = nullptr; }

	bool IsBound() const
	{
		return IsValid(BoundObject);
	}

	bool IsBoundTo(UObject* Object) const
	{
		if (!IsBound() || !IsValid(Object)) { return false; }
		return Object == BoundObject;
	}

	UObject* GetBoundObject()
	{
		return IsBound() ? BoundObject : nullptr;
	}

	bool CanManipulateFrom(UObject* Object) const
	{
		if (!IsBound()) { return true; }
		return IsBoundTo(Object);
	}

protected:
	UPROPERTY(EditAnywhere, BlueprintReadonly, Category = "HexingToken")
	FName Name = "HexingToken";
	UPROPERTY(EditAnywhere, meta = (Category = "HexingToken", Multiline = "true"))
	FText Description;

	FGuid InternalID = FGuid::NewGuid();

	UPROPERTY()
	TObjectPtr<UObject> BoundObject = nullptr;
};
