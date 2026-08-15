// written by @julia.hx - published under MIT license

#include "HexingTokens/HexingScalarTokenFactory.h"
#include "HexingCore/Public/HexingTokens/HexingScalarToken.h"

UHexingScalarTokenFactory::UHexingScalarTokenFactory()
{
	SupportedClass = UHexingScalarToken::StaticClass();
}

UObject* UHexingScalarTokenFactory::FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn)
{
	return NewObject<UHexingScalarToken>(InParent, Class, Name, Flags, Context);
}

bool UHexingScalarTokenFactory::ShouldShowInNewMenu() const
{
	return true;
}
