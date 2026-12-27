#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Compare the compiled ABI with HijriDate 2.7.0 across its recorded interval."""
import ctypes as ct
from importlib.metadata import version
from pathlib import Path
import sys
from hijridate import Gregorian, Hijri
from hijridate.ummalqura import MONTH_STARTS

class Fields(ct.Structure):
    _fields_ = [("year", ct.c_int64), ("month", ct.c_int32), ("day", ct.c_int32),
                ("auxiliary", ct.c_int32), ("special", ct.c_bool)]

FieldsFn = ct.CFUNCTYPE(ct.c_bool, ct.c_void_p, ct.c_int64, ct.POINTER(Fields))
StartFn = ct.CFUNCTYPE(ct.c_bool, ct.c_void_p, ct.c_int64, ct.POINTER(ct.c_int64))
MoveFn = ct.CFUNCTYPE(ct.c_bool, ct.c_void_p, ct.c_int64, ct.c_int32, ct.POINTER(ct.c_int64))

class Provider(ct.Structure):
    _fields_ = [("size", ct.c_size_t), ("abi", ct.c_uint32), ("name", ct.c_char_p),
                ("fields", FieldsFn), ("format", ct.c_void_p), ("start", StartFn),
                ("months", MoveFn), ("years", MoveFn)]

def main(path):
    if version("hijridate") != "2.7.0":
        raise RuntimeError("This audit requires hijridate==2.7.0")
    module = ct.CDLL(str(Path(path).resolve(strict=True)))
    getter = module.infiltratr_temporal_calendar_provider_v1
    getter.restype = ct.POINTER(Provider)
    handle = getter()
    p = handle.contents
    if (p.size, p.abi, p.name) != (ct.sizeof(Provider), 1, b"islamic-umalqura"):
        raise RuntimeError("Wrong provider or ABI")
    days = moves = 0
    for jd in range(MONTH_STARTS[0]+2400000, MONTH_STARTS[-1]+2400000):
        h = Gregorian.fromordinal(jd-1721425).to_hijri()
        result, start = Fields(), ct.c_int64()
        if not p.fields(handle, jd, ct.byref(result)) or (
                result.year, result.month, result.day, result.auxiliary, result.special
        ) != (*h.datetuple(), 0, False):
            raise ValueError(("fields", jd, h, result.year, result.month, result.day))
        if not p.start(handle, jd, ct.byref(start)) or start.value != jd-h.day+1:
            raise ValueError(("start", jd, start.value))
        days += 1
        for distance, fn in ((1,p.months),(-1,p.months),(12,p.years),(-12,p.years)):
            year, month = divmod(h.year*12+h.month-1+distance,12)
            if year < 1343 or year > 1500:
                continue
            target = Hijri(year,month+1,1)
            expected = target.to_julian()+min(h.day,target.month_length())-1
            out = ct.c_int64()
            if not fn(handle,jd,1 if distance > 0 else -1,ct.byref(out)) or out.value != expected:
                raise ValueError(("move", jd, distance, expected, out.value))
            moves += 1
    print(f"PASS {days} dates, {days} month starts, {moves} month/year moves")

if __name__ == "__main__":
    main(sys.argv[1])
