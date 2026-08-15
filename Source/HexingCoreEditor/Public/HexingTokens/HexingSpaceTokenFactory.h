// Copyright @julia.hx - all rights reserved.

#pragma once

#include "Factories/Factory.h"
#include "HexingSpaceTokenFactory.generated.h"

UCLASS()
class HEXINGCOREEDITOR_API UHexingSpaceTokenFactory : public UFactory
{
	GENERATED_BODY()

public:
	UHexingSpaceTokenFactory();
	UObject* FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn);
	virtual bool ShouldShowInNewMenu() const override;
};
