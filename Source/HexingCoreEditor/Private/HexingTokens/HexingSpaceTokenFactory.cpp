// written by @julia.hx - published under MIT license

#include "HexingTokens/HexingSpaceTokenFactory.h"
#include "HexingCore/Public/HexingTokens/HexingSpaceToken.h"

UHexingSpaceTokenFactory::UHexingSpaceTokenFactory()
{
	SupportedClass = UHexingSpaceToken::StaticClass();
}

UObject* UHexingSpaceTokenFactory::FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn)
{
	return NewObject<UHexingSpaceToken>(InParent, Class, Name, Flags, Context);
}

bool UHexingSpaceTokenFactory::ShouldShowInNewMenu() const
{
	return true;
}
