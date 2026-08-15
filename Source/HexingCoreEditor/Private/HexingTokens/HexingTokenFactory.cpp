// written by @julia.hx - published under MIT license

#include "HexingTokens/HexingTokenFactory.h"
#include "HexingCore/Public/HexingTokens/HexingToken.h"

UHexingTokenFactory::UHexingTokenFactory()
{
	SupportedClass = UHexingToken::StaticClass();
}

UObject* UHexingTokenFactory::FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn)
{
	return NewObject<UHexingToken>(InParent, Class, Name, Flags, Context);
}

bool UHexingTokenFactory::ShouldShowInNewMenu() const
{
	return true;
}
