// written by @julia.hx - published under MIT license

#pragma once

#include "Factories/Factory.h"
#include "HexingScalarTokenFactory.generated.h"

UCLASS()
class HEXINGCOREEDITOR_API UHexingScalarTokenFactory : public UFactory
{
	GENERATED_BODY()

public:
	UHexingScalarTokenFactory();
	UObject* FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn);
	virtual bool ShouldShowInNewMenu() const override;
};
