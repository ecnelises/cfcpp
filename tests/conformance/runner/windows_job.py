"""Bound one compiler tree, including the frontend and linker, on Windows."""
import _winapi as win
from contextlib import ExitStack
import ctypes as ct
from ctypes.wintypes import BOOL, DWORD, HANDLE, LPCWSTR
import math
import msvcrt
import os
import subprocess
import time


# JOBOBJECT_EXTENDED_LIMIT_INFORMATION from winnt.h. The six IO_COUNTERS
# entries and the two time limits are 64-bit even on a 32-bit host.
class BasicLimits(ct.Structure):
    _fields_ = [("process_time", ct.c_int64), ("job_time", ct.c_int64),
                ("flags", DWORD), ("min_set", ct.c_size_t), ("max_set", ct.c_size_t),
                ("processes", DWORD), ("affinity", ct.c_size_t),
                ("priority", DWORD), ("scheduling", DWORD)]


class ExtendedLimits(ct.Structure):
    _fields_ = [("basic", BasicLimits), ("io", ct.c_uint64 * 6),
                ("process_memory", ct.c_size_t), ("job_memory", ct.c_size_t),
                ("peak_process", ct.c_size_t), ("peak_job", ct.c_size_t)]


kernel = ct.WinDLL("kernel32", use_last_error=True)
kernel.CreateJobObjectW.argtypes = [ct.c_void_p, LPCWSTR]
kernel.CreateJobObjectW.restype = HANDLE
kernel.SetInformationJobObject.argtypes = [HANDLE, ct.c_int, ct.c_void_p, DWORD]
kernel.SetInformationJobObject.restype = BOOL
kernel.AssignProcessToJobObject.argtypes = [HANDLE, HANDLE]
kernel.AssignProcessToJobObject.restype = BOOL
kernel.ResumeThread.argtypes = [HANDLE]
kernel.ResumeThread.restype = DWORD

JOB_OBJECT_LIMIT_JOB_MEMORY = 0x200
JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE = 0x2000
JOB_OBJECT_EXTENDED_LIMIT_INFORMATION = 9
CREATE_SUSPENDED = 0x4


def make_job(handles, memory_mib):
    job = kernel.CreateJobObjectW(None, None)
    if not job:
        raise ct.WinError(ct.get_last_error())
    handles.callback(win.CloseHandle, job)
    limits = ExtendedLimits()
    limits.basic.flags = JOB_OBJECT_LIMIT_JOB_MEMORY | JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE
    limits.job_memory = memory_mib * 1024**2
    if not kernel.SetInformationJobObject(job, JOB_OBJECT_EXTENDED_LIMIT_INFORMATION,
                                          ct.byref(limits), ct.sizeof(limits)):
        raise ct.WinError(ct.get_last_error())
    return job


def stop_process(process):
    if win.WaitForSingleObject(process, 0) == win.WAIT_OBJECT_0:
        return
    try:
        win.TerminateProcess(process, 1)
    except PermissionError:
        # A process can finish between the poll and TerminateProcess.
        # Preserve the original limit error only after confirming exit.
        if win.WaitForSingleObject(process, 5000) != win.WAIT_OBJECT_0:
            raise
    else:
        win.WaitForSingleObject(process, 5000)


def run(command, cwd, timeout, streams, memory_mib, file_mib, env):
    # Use the same CreateProcess binding as subprocess. Popen closes the
    # primary thread handle before we can assign the suspended process.
    with ExitStack() as handles:
        job = make_job(handles, memory_mib)
        current = win.GetCurrentProcess()
        inherited = []
        for stream in streams:
            handle = msvcrt.get_osfhandle(stream.fileno())
            duplicate = win.DuplicateHandle(current, handle, current, 0, True,
                                             win.DUPLICATE_SAME_ACCESS)
            handles.callback(win.CloseHandle, duplicate)
            inherited.append(duplicate)
        startup = subprocess.STARTUPINFO(dwFlags=win.STARTF_USESTDHANDLES,
                                         hStdInput=inherited[0], hStdOutput=inherited[1],
                                         hStdError=inherited[2],
                                         lpAttributeList={"handle_list": inherited})
        process, thread, _, _ = win.CreateProcess(
            None, subprocess.list2cmdline(command), None, None, True,
            CREATE_SUSPENDED | win.CREATE_NO_WINDOW, env,
            os.fspath(cwd) if cwd is not None else None, startup)
        handles.callback(win.CloseHandle, process)
        handles.callback(win.CloseHandle, thread)
        try:
            # Never run an unbounded compiler if the host forbids nesting.
            if not kernel.AssignProcessToJobObject(job, process):
                raise ct.WinError(ct.get_last_error())
            if kernel.ResumeThread(thread) == 0xffffffff:
                raise ct.WinError(ct.get_last_error())
            deadline = time.monotonic() + timeout
            while True:
                remaining = deadline - time.monotonic()
                if remaining <= 0:
                    raise subprocess.TimeoutExpired(command, timeout)
                wait = win.WaitForSingleObject(process, min(50, math.ceil(remaining * 1000)))
                if any(os.fstat(f.fileno()).st_size > file_mib * 1024**2 for f in streams[1:]):
                    raise OSError(f"compiler output exceeds {file_mib} MiB")
                if wait == win.WAIT_OBJECT_0:
                    return win.GetExitCodeProcess(process)
        except BaseException:
            stop_process(process)
            raise
