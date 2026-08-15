// written by @julia.hx - published under MIT license

#pragma once

#include "Factories/Factory.h"
#include "HexingMessageTokenFactory.generated.h"

UCLASS()
class HEXINGCOREEDITOR_API UHexingMessageTokenFactory : public UFactory
{
	GENERATED_BODY()

public:
	UHexingMessageTokenFactory();
	UObject* FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn);
	virtual bool ShouldShowInNewMenu() const override;
};
