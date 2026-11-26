#ifdef _WIN32
#include <Windows.h>
#include <shobjidl.h> 
#endif

#include <string>
class OS{
		public:
#ifdef _WIN32
			static std::wstring OpenFileDialog(HWND ownerHwnd);
#endif
		private:
};
