#include <windows.h>
#include <tlhelp32.h>
typedef LONG(NTAPI* NtSuspendProcess)(IN HANDLE ProcessHandle);
void SuspendProcess(DWORD process_id) {
	HANDLE processHandle = OpenProcess(PROCESS_ALL_ACCESS, FALSE, process_id);
	NtSuspendProcess pfnNtSuspendProcess =
		(NtSuspendProcess)GetProcAddress(GetModuleHandle(L"ntdll"), "NtSuspendProcess");
	pfnNtSuspendProcess(processHandle);
	CloseHandle(processHandle);
}

typedef LONG(NTAPI* NtResumeProcess)(IN HANDLE ProcessHandle);
void ResumeProcess(DWORD process_id) {
	HANDLE processHandle = OpenProcess(PROCESS_ALL_ACCESS, FALSE, process_id);
	NtResumeProcess pfnNtResumeProcess =
		(NtResumeProcess)GetProcAddress(GetModuleHandle(L"ntdll"), "NtResumeProcess");
	pfnNtResumeProcess(processHandle);
	CloseHandle(processHandle);
}


void main() {
	SuspendProcess(20488);
	Sleep(5000);
	ResumeProcess(20488);
}