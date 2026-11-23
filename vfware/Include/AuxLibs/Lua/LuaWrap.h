
#ifndef __LUA_WRAP__
#define __LUA_WRAP__


#include "luaStack.h"
#include "../../APIs/System.h"

#include <assert.h>
#include <string.h>

/*
** macros for thread synchronization inside Lua core machine:
** all accesses to the global state and to global objects are synchronized.
** Because threads can read the stack of other threads
** (when running garbage collection),
** a thread must also synchronize any write-access to its own stack.
** Unsynchronized accesses are allowed only when reading its own stack,
** or when reading immutable fields from global objects
** (such as string values and udata values). 
*/
#ifndef lua_lock
#define lua_lock(L)	((void) 0)
#endif

#ifndef lua_unlock
#define lua_unlock(L)	((void) 0)
#endif


class LuaWrap
	: public luaStack
{
public:
	LuaWrap(lua_State* luaVM);
	~LuaWrap();

	LuaWrap * NewThread();

	template<typename R>
		R GetField(const char* name, const R defaultValue)
	{
		Guard  guard(this);
		
        if(get_field(name) == 1) {
        	R temp = __Lua_Wrapper_Detail__::GetValue<R>()(*this, -1);
        	lua_settop(m_pluaVM, -2);
        	return temp;
        }
 		return defaultValue;
	}

	template<typename R>
		void SetField(const char* name, R value)
	{
		Guard guard(this);
		
		Push(value);
		set_field(name);
	}
	
	class Guard
	{
	public:
		Guard(LuaWrap* wrap):m_luaWrap(wrap)
		{
			assert(m_luaWrap);
			m_luaWrap->lock();
		}
		~Guard() {
			assert(m_luaWrap);
			m_luaWrap->unlock();
		}
	private:
		LuaWrap* m_luaWrap;
	};
	
public:
	bool LoadFile(const char* filename)
	{
		return luaL_dofile(m_pluaVM, filename) == 0;
	}
	bool LoadString(const char* buffer)
	{
		return LoadBuffer(buffer, strnlen(buffer, 1024));
	}
	bool LoadBuffer(const char* buffer, size_t size)
	{
		#if LUA_VERSION_NUM == 500
		// Lua 5.0
		return lua_dobuffer(m_pluaVM, buffer, size, "LuaWrap") == 0;
	#else
		// Lua 5.1+
		// 1. 
		if (luaL_loadbuffer(m_pluaVM, buffer, size, "LuaWrap") != LUA_OK) {
			return false;
		}
		// 2. 
		if (lua_pcall(m_pluaVM, 0, LUA_MULTRET, 0) != LUA_OK) {
			return false;
		}
		return true;
	#endif

	}

	void Register(const char* func, lua_CFunction f)
	{
		lua_register(m_pluaVM, func, f);
	}
private:
	void lock() { lua_lock(m_pluaVM); };
	void unlock() { lua_unlock(m_pluaVM); };
	int  get_field(const char *name);
	int  set_field(const char *name);
	
	friend class Guard;

	lua_State* m_pParentLuaVM;
};

#endif

//
// End of "$Id: LuaWrap.h 1938 2006-02-20 07:54:38Z wanghw $"
//

