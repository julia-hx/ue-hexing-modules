// written by @julia.hx - published under MIT license

#pragma once

#include "Factories/Factory.h"
#include "HexingSignalTokenFactory.generated.h"

UCLASS()
class HEXINGCOREEDITOR_API UHexingSignalTokenFactory : public UFactory
{
	GENERATED_BODY()

public:
	UHexingSignalTokenFactory();
	UObject* FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn);
	virtual bool ShouldShowInNewMenu() const override;
};
