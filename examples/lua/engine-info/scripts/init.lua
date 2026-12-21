if type(Engine) ~= "table" or type(Engine.GetLuaBackend) ~= "function" then
    return
end
local backend = Engine.GetLuaBackend()
local version = type(Engine.GetLuaVersion) == "function"
    and Engine.GetLuaVersion() or "unknown"
print("[Engine Info] " .. tostring(backend) .. " " .. tostring(version))
