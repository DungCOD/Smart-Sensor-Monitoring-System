#pragma once

enum class ErrorCode
{
    OK,
    Timeout,
    NotReady,
    InvalidParam,
    HardwareError
};

inline const char *errorToString(ErrorCode err)
{
    switch (err)
    {
    case ErrorCode::OK:
        return "OK";
    case ErrorCode::Timeout:
        return "Timeout";
    case ErrorCode::NotReady:
        return "NotReady";
    case ErrorCode::InvalidParam:
        return "InvalidParam";
    case ErrorCode::HardwareError:
        return "HardwareError";
    default:
        return "Unknown";
    }
}
