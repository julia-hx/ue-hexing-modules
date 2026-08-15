// written by @julia.hx - published under MIT license

#include "HexingTokens/HexingMessageTokenFactory.h"
#include "HexingCore/Public/HexingTokens/HexingMessageToken.h"

UHexingMessageTokenFactory::UHexingMessageTokenFactory()
{
	SupportedClass = UHexingMessageToken::StaticClass();
}

UObject* UHexingMessageTokenFactory::FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn)
{
	return NewObject<UHexingMessageToken>(InParent, Class, Name, Flags, Context);
}

bool UHexingMessageTokenFactory::ShouldShowInNewMenu() const
{
	return true;
}
