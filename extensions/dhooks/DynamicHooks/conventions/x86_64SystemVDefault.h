/**
* =============================================================================
* DynamicHooks-x86_64
* Copyright (C) 2024 Benoist "Kenzzer" André. All rights reserved.
* Copyright (C) 2024 AlliedModders LLC.  All rights reserved.
* =============================================================================
*
* This software is provided 'as-is', without any express or implied warranty.
* In no event will the authors be held liable for any damages arising from 
* the use of this software.
* 
* Permission is granted to anyone to use this software for any purpose, 
* including commercial applications, and to alter it and redistribute it 
* freely, subject to the following restrictions:
*
* 1. The origin of this software must not be misrepresented; you must not 
* claim that you wrote the original software. If you use this software in a 
* product, an acknowledgment in the product documentation would be 
* appreciated but is not required.
*
* 2. Altered source versions must be plainly marked as such, and must not be
* misrepresented as being the original software.
*
* 3. This notice may not be removed or altered from any source distribution.
*/

#ifndef _X86_64_SYSTEMV_DEFAULT_H
#define _X86_64_SYSTEMV_DEFAULT_H

// ============================================================================
// >> INCLUDES
// ============================================================================
#include "../convention.h"

// ============================================================================
// >> CLASSES
// ============================================================================
class x86_64SystemVDefault : public ICallingConvention
{
public:
	x86_64SystemVDefault(std::vector<DataTypeSized_t>& vecArgTypes, DataTypeSized_t returnType, int iAlignment = 8);
	virtual ~x86_64SystemVDefault() = default;

	virtual std::vector<Register_t> GetRegisters() override;
	virtual int GetPopSize() override;

	virtual int GetArgStackSize() override;
	virtual void** GetStackArgumentPtr(CRegisters* registers) override;

	virtual int GetArgRegisterSize() override;

	virtual void* GetArgumentPtr(unsigned int index, CRegisters* registers) override;
	virtual void ArgumentPtrChanged(unsigned int index, CRegisters* registers, void* argumentPtr) override;

	virtual void* GetReturnPtr(CRegisters* registers) override;
	virtual void ReturnPtrChanged(CRegisters* registers, void* returnPtr) override;

	virtual void SaveReturnValue(CRegisters* registers) override;
	virtual void RestoreReturnValue(CRegisters* registers) override;

	virtual void SaveCallArguments(CRegisters* pRegisters) override;
	virtual void RestoreCallArguments(CRegisters* pRegisters) override;

	virtual void ReturnValueFromRegisters(CRegisters* registers) override;
	virtual void ReturnValueToRegisters(CRegisters* registers) override;

protected:
	// A float/double return value comes back in xmm0, which also holds the first float/double argument.
	// For such a function the return value lives in m_pReturnBuffer, so that it neither overwrites the
	// argument nor gets overwritten by it while the hooks run (see GetReturnPtr). None otherwise.
	Register_t m_sharedReturnRegister = None;
	std::unique_ptr<std::uint8_t[]> m_pReturnBuffer;
};

#endif // _X86_64_SYSTEMV_DEFAULT_H
