// written by @julia.hx - published under MIT license

#pragma once

#include "Factories/Factory.h"
#include "HexingTokenFactory.generated.h"

UCLASS()
class HEXINGCOREEDITOR_API UHexingTokenFactory : public UFactory
{
	GENERATED_BODY()

public:
	UHexingTokenFactory();
	UObject* FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn);
	virtual bool ShouldShowInNewMenu() const override; // Oh Holy FUCK
};
