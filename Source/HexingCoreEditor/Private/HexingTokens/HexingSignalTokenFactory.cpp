// written by @julia.hx - published under MIT license

#include "HexingTokens/HexingSignalTokenFactory.h"
#include "HexingCore/Public/HexingTokens/HexingSignalToken.h"

UHexingSignalTokenFactory::UHexingSignalTokenFactory()
{
	SupportedClass = UHexingSignalToken::StaticClass();
}

UObject* UHexingSignalTokenFactory::FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn)
{
	return NewObject<UHexingSignalToken>(InParent, Class, Name, Flags, Context);
}

bool UHexingSignalTokenFactory::ShouldShowInNewMenu() const
{
	return true;
}
