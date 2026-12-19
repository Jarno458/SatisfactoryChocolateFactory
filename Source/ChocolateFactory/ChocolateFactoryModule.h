#pragma once

#include "Modules/ModuleManager.h"

class FArchipelagoModule : public FDefaultGameModuleImpl {
public:
	virtual bool IsGameModule() const override { return true; }
};