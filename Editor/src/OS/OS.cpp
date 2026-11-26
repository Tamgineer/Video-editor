#include "OS.h"

#ifdef _WIN32
// Helper function that opens the native Windows dialog and returns the path
std::wstring OS::OpenFileDialog(HWND ownerHwnd = nullptr)
{
	std::wstring filePath;

	HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
	const bool shouldUninitialize = SUCCEEDED(hr);

	if (SUCCEEDED(hr) || hr == RPC_E_CHANGED_MODE)
	{
		IFileOpenDialog* pFileOpen = nullptr;
		hr = CoCreateInstance(
			CLSID_FileOpenDialog,
			nullptr,
			CLSCTX_INPROC_SERVER,
			IID_IFileOpenDialog,
			reinterpret_cast<void**>(&pFileOpen));

		if (SUCCEEDED(hr) && pFileOpen)
		{
			hr = pFileOpen->Show(ownerHwnd);
			if (SUCCEEDED(hr))
			{
				IShellItem* pItem = nullptr;
				hr = pFileOpen->GetResult(&pItem);
				if (SUCCEEDED(hr) && pItem)
				{
					PWSTR pszFilePath = nullptr;
					hr = pItem->GetDisplayName(SIGDN_FILESYSPATH, &pszFilePath);
					if (SUCCEEDED(hr) && pszFilePath)
					{
						filePath = pszFilePath;
						CoTaskMemFree(pszFilePath);
					}
					pItem->Release();
				}
			}
			pFileOpen->Release();
		}
	}

	if (shouldUninitialize)
	{
		CoUninitialize();
	}

	return filePath;
}
#endif