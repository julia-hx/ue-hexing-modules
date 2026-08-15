// written by @julia.hx - published under MIT license

#include "HexingTokens/HexingPulseTokenFactory.h"
#include "HexingCore/Public/HexingTokens/HexingPulseToken.h"

UHexingPulseTokenFactory::UHexingPulseTokenFactory()
{
	SupportedClass = UHexingPulseToken::StaticClass();
}

UObject* UHexingPulseTokenFactory::FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn)
{
	return NewObject<UHexingPulseToken>(InParent, Class, Name, Flags, Context);
}

bool UHexingPulseTokenFactory::ShouldShowInNewMenu() const
{
	return true;
}
