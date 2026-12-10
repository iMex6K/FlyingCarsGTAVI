--[[
    FlyingCars.luau - Flying Cars for GTA VI: the flying cars cheat from GTA San Andreas in GTA VI.

    Runtime : VISE 0.3.x Luau (vise-luau.asi), GTA VI Xbox build 1.0.2.1 on a LarpCity-based emulator.
    Install : bin\scripts\FlyingCars.luau  (VISE hot-reloads the file when it is saved)
    Partner : bin\plugins\FlyingCars.asi    (music, sounds, on-screen message, engine sound fix,
                                                contact picture). The script works without it, you just
                                                lose those extras.

    Turning the cheat on and off
        Phone      : call "Carl Johnson" in the contacts (the renamed Joey contact)
        Keyboard   : type RIPAZHA (the original PC cheat) or press Ctrl + Shift + U
        Controller : on foot  D-pad Left, Right, Left, Right, Down
                     in a car D-pad Right three times quickly (also toggles the headlights)
    The cheat always starts switched off.

    Flying (cheat on, in a car)
        Get up to speed (about 60 km/h) and pull the nose up: left stick back, or Num5 / Arrow Down.
        Num8 / Arrow Up pushes the nose down. Steering turns and banks the car, the brake slows it down.
        The car keeps its momentum and slides, and below about 80 km/h it loses lift.
        Back on all four wheels means normal driving again.

    How the parts talk to each other
        The script writes a few values with vise.storage. VISE saves them immediately to
        bin\scripts\.data\FlyingCars.json, and the plugin polls that file:
            enabled  (bool)    cheat state, informational
            flying   (bool)    car is airborne under script control -> plugin keeps the wheels spinning
            music_on (bool)    fade the flight song in or out
            sfx_seq  (number)  incremented on every activation -> plugin plays the activation sound
            toast    (string)  message id for the on-screen message ("cheat_on" / "cheat_off")
            toast_seq(number)  incremented for every message
]]

---------------------------------------------------------------------------
-- Settings. Edit and save, VISE reloads the script.
---------------------------------------------------------------------------
local CFG = {
    -- Take-off and lift. The car stays a car with wings, it does not turn into a plane.
    takeoff_speed = 16.0, -- m/s (~58 km/h): from here on, nose up lifts the car off
    hover_speed = 22.0, -- m/s (~80 km/h): at this speed lift just carries the car
    max_lift_g = 1.6, -- upper limit for lift, in g
    aoa_lift = 2.0, -- extra lift when the nose is above the flight path

    -- Thrust
    accel = 11.0, -- m/s^2 at full throttle in the air
    brake = 16.0, -- m/s^2 at full brake in the air
    air_top_speed = 1.15, -- top speed in the air = the car's road top speed times this
    fallback_drag = 0.008, -- air drag when the game does not report a top speed

    -- Handling
    grip = 1.1, -- how fast the flight direction follows the nose (lower = more sliding)
    weathervane = 1.2, -- how strongly the nose follows the flight path (drops when too slow)
    pitch_rate = 1.1, -- rad/s nose up / down
    pitch_smooth = 3.0, -- pitch inertia
    max_pitch = 1.1, -- rad (~63 degrees)
    yaw_rate = 1.4, -- rad/s turning in the air
    bank_angle = 0.5, -- rad of roll while steering
    invert_pitch = false, -- true = stick forward pulls the nose up
    land_delay = 0.6, -- seconds on all wheels before normal driving resumes

    -- Cheat combos
    car_combo_taps = 3, -- in a car: D-pad Right this many times (0 = off)
    combo_timeout = 2.5, -- seconds allowed between two inputs of a combo

    -- Phone contact
    cj_contact = true, -- rename the contact "Joey" to "Carl Johnson" and toggle the cheat by calling him

    -- Music (needs the plugin and a music.mp3)
    music = true,
    music_delay = 3.0, -- seconds in the air before the radio goes off and the song fades in
    music_stop_delay = 0.8, -- seconds on the ground before the song fades out
    radio_off = true, -- switch the car radio off while the song plays

    -- Nitro look at high speed in the air
    boost_fx = true,
    boost_start_kmh = 150, -- the effect starts here
    boost_full_kmh = 260, -- counts as top speed from here on
    boost_rise = 0.45, -- how fast the effect builds up (lower = slower)
    boost_max = 2.0, -- strength after holding top speed (1 = the game's normal nitro look)
    boost_peak_seconds = 4.0, -- seconds at top speed until full strength

    debug = false, -- true = log phone events to vise.log
}

---------------------------------------------------------------------------
-- Constants
---------------------------------------------------------------------------
local LOG_PREFIX = "FlyingCars: "
local PLAYER_CONTROL = 0 -- control index of the local player for PAD:: natives
local ROT_ORDER = 2 -- rotation order used with GET/SET_ENTITY_ROTATION (values are radians in GTA VI)
local GRAVITY = 9.81

-- Game input names (verified in game for build 1.0.2.1). PAD natives take joaat(name).
local INPUT = {
    accelerate = vise.joaat("INPUT_VEH_ACCELERATE"),
    brake = vise.joaat("INPUT_VEH_BRAKE"),
    steer = vise.joaat("INPUT_VEH_MOVE_LR"),
    pitch = vise.joaat("INPUT_VEH_MOVE_UD"),
    headlight = vise.joaat("INPUT_VEH_HEADLIGHT"), -- D-pad Right in a car
}

-- On foot the D-pad reaches scripts as menu inputs. In a car only Right does (as INPUT_VEH_HEADLIGHT).
local DPAD = {
    LEFT = vise.joaat("INPUT_GAME_MENU_LEFT"),
    RIGHT = vise.joaat("INPUT_GAME_MENU_RIGHT"),
    DOWN = vise.joaat("INPUT_GAME_MENU_DOWN"),
}

local KEYBOARD_COMBO = { "R", "I", "P", "A", "Z", "H", "A" }
local KEYBOARD_COMBO_KEYS = { "R", "I", "P", "A", "Z", "H" }
local DPAD_COMBO = { "LEFT", "RIGHT", "LEFT", "RIGHT", "DOWN" }

-- Phone: the UI event queue of the "cellphone" app (joaat("cellphone")). Every event is six u32 words.
local PHONE_QUEUE = 0xC44A10D7
local PHONE_EVENT_FOCUS = 0x984750E7 -- [event, index, item id, ...]
local PHONE_EVENT_SELECT = 0xB841988C -- [event, depth, action or item id, ...]
local PHONE_ID_JOEY = 0xDFA7F6E3 -- joaat("joey"): the contact card that is open
local PHONE_ID_CALL = 0x6273D2ED -- joaat("call"): the call button on a contact card

-- Text labels that spell "Joey" on the phone (label hashes from shyncf-source/gta6-runtime-hashes).
local JOEY_LABELS = { 0x8D5A5CBF, 0xB4E8189D, 0xF22C2FF3 }
local CJ_NAME = "Carl Johnson"

-- Timecycle modifier "Vehicle_NitrousBoost" (hash from ragetools/vi-data timecycles.json).
local NITRO_TIMECYCLE = 0xB2DF0F32

---------------------------------------------------------------------------
-- Small helpers
---------------------------------------------------------------------------
local function log(msg: string)
    vise.log(LOG_PREFIX .. msg)
end

local function clamp(v: number, lo: number, hi: number): number
    if v < lo then return lo end
    if v > hi then return hi end
    return v
end

local function wrap_pi(a: number): number
    while a > math.pi do a -= 2 * math.pi end
    while a < -math.pi do a += 2 * math.pi end
    return a
end

-- The input with the larger deflection wins (keyboard vs. controller).
local function stronger(a: number, b: number): number
    if math.abs(a) >= math.abs(b) then return a end
    return b
end

local function key(name: string): number
    return if vise.input.is_down(name) then 1.0 else 0.0
end

-- Every native goes through pcall: a failing native must never stop the script.
local function call(name: string, sig: string, ...): (boolean, ...any)
    return pcall(vise.native.call, name, sig, ...)
end

-- NUL-terminated text buffer for natives that take a C string.
local function cstring(text: string): buffer
    local b = buffer.create(#text + 1)
    buffer.writestring(b, 0, text)
    return b
end

local function control_just_pressed(hash: number): boolean
    local ok, v = call("PAD::IS_CONTROL_JUST_PRESSED", "i32,u32->b", PLAYER_CONTROL, hash)
    return ok and v == true
end

local function control_value(hash: number): number
    local ok, v = call("PAD::GET_CONTROL_NORMAL", "i32,u32->f32", PLAYER_CONTROL, hash)
    if ok and type(v) == "number" and v == v then return v end
    return 0.0
end

local function bump_counter(name: string)
    local n = vise.storage.get(name)
    vise.storage.set(name, (if type(n) == "number" then n else 0) + 1)
end

---------------------------------------------------------------------------
-- State
---------------------------------------------------------------------------
local clock = 0.0 -- seconds since the script was loaded
local enabled = false
local flying = false
local land_timer = 0.0
local pitch_vel = 0.0
local air_drag = CFG.fallback_drag

-- Reset everything the plugin reads, so a reload never leaves music playing or wheels spinning.
vise.storage.set("enabled", false)
vise.storage.set("flying", false)
vise.storage.set("music_on", false)

---------------------------------------------------------------------------
-- Plugin messages
---------------------------------------------------------------------------
local function show_message(id: string)
    vise.storage.set("toast", id)
    bump_counter("toast_seq")
end

local flying_flag = false
local function set_flying_flag(on: boolean)
    if flying_flag == on then return end
    flying_flag = on
    vise.storage.set("flying", on)
end

---------------------------------------------------------------------------
-- Nitro look: the game's nitro timecycle plus camera motion blur. It builds up slowly with
-- speed and keeps growing for a few seconds while the car holds top speed.
---------------------------------------------------------------------------
local nitro_level = 0.0
local nitro_peak = 0.0
local nitro_active = false

local function nitro_off()
    nitro_level, nitro_peak = 0.0, 0.0
    if nitro_active then
        nitro_active = false
        call("GRAPHICS::CLEAR_TIMECYCLE_MODIFIER", "->")
    end
end

local function update_nitro(speed: number, airborne: boolean, dt: number)
    if not CFG.boost_fx then
        nitro_off()
        return
    end

    local target = 0.0
    if airborne then
        local range = CFG.boost_full_kmh - CFG.boost_start_kmh
        target = clamp((speed * 3.6 - CFG.boost_start_kmh) / range, 0, 1)
    end

    if target >= 0.98 then
        nitro_peak = math.min(1, nitro_peak + dt / CFG.boost_peak_seconds)
    else
        nitro_peak = math.max(0, nitro_peak - dt / 1.5)
    end
    target *= 1 + (CFG.boost_max - 1) * nitro_peak

    local rate = if target > nitro_level then CFG.boost_rise else 1.5
    nitro_level += (target - nitro_level) * math.min(1, dt * rate)

    if nitro_level < 0.02 then
        if target == 0 then nitro_off() end
        return
    end
    if not nitro_active then
        nitro_active = call("GRAPHICS::_SET_TIMECYCLE_MODIFIER_BY_HASH", "u32->", NITRO_TIMECYCLE)
        if not nitro_active then
            CFG.boost_fx = false
            log("nitro timecycle not available, effect disabled")
            return
        end
    end
    call("GRAPHICS::SET_TIMECYCLE_MODIFIER_STRENGTH", "f32->", nitro_level)
    call("CAMERA::SET_GAMEPLAY_CAM_MAX_MOTION_BLUR_STRENGTH_THIS_UPDATE", "f32->", math.min(1, nitro_level))
end

---------------------------------------------------------------------------
-- Cheat on / off
---------------------------------------------------------------------------
local function set_enabled(on: boolean, source: string)
    enabled = on
    vise.storage.set("enabled", on)
    if not on then
        flying = false
        set_flying_flag(false)
        nitro_off()
    end
    if on then bump_counter("sfx_seq") end
    show_message(if on then "cheat_on" else "cheat_off")
    log((if on then "ON" else "OFF") .. " (" .. source .. ")")
end

local function toggle(source: string)
    set_enabled(not enabled, source)
end

-- Advances a combo by one input. Returns the new position, the time of the input and whether
-- the combo is complete.
local function combo_step(combo: { string }, pos: number, last_t: number, input: string): (number, number, boolean)
    if clock - last_t > CFG.combo_timeout then pos = 0 end
    if combo[pos + 1] == input then
        pos += 1
    elseif combo[1] == input then
        pos = 1
    else
        pos = 0
    end
    if pos == #combo then
        return 0, clock, true
    end
    return pos, clock, false
end

local function phone_in_hand(): boolean
    local ok_p, ped = call("PLAYER::PLAYER_PED_ID", "->h")
    if not ok_p or ped == nil then return false end
    local ok, on = call("PED::IS_PED_RUNNING_MOBILE_PHONE_TASK", "h,b->b", ped, false)
    return ok and on == true
end

local keyboard_pos, keyboard_t = 0, 0.0
local dpad_pos, dpad_t = 0, 0.0
local car_taps, car_tap_t = 0, -10.0

local function check_combos()
    -- Keyboard: RIPAZHA
    for _, k in KEYBOARD_COMBO_KEYS do
        if vise.input.just_pressed(k) then
            local done
            keyboard_pos, keyboard_t, done = combo_step(KEYBOARD_COMBO, keyboard_pos, keyboard_t, k)
            if done then toggle("RIPAZHA") end
        end
    end

    -- Keyboard: Ctrl + Shift + U
    if vise.input.just_pressed("U") and vise.input.is_down("CTRL") and vise.input.is_down("SHIFT") then
        toggle("Ctrl+Shift+U")
    end

    if not vise.native.available() then return end

    -- Controller in a car: D-pad Right several times in a row
    if CFG.car_combo_taps > 0 and control_just_pressed(INPUT.headlight) then
        if clock - car_tap_t > 0.6 then car_taps = 0 end
        car_taps += 1
        car_tap_t = clock
        if car_taps >= CFG.car_combo_taps then
            car_taps = 0
            toggle("D-pad Right x" .. CFG.car_combo_taps)
        end
    end

    -- Controller on foot: D-pad combo. Ignored while the phone is out, because the D-pad
    -- navigates the phone then.
    if phone_in_hand() then
        dpad_pos = 0
        return
    end
    for dir, hash in DPAD do
        if control_just_pressed(hash) then
            local done
            dpad_pos, dpad_t, done = combo_step(DPAD_COMBO, dpad_pos, dpad_t, dir)
            if done then toggle("D-pad combo") end
        end
    end
end

---------------------------------------------------------------------------
-- Phone: "Joey" becomes "Carl Johnson", and calling him toggles the cheat.
--
-- The phone script reads its input from the UI event queue "cellphone". Peeking that queue
-- copies the newest event without removing it, so the game still sees everything.
-- Opening Joey's card and pressing Call produces:
--     focus  [0x984750E7, i, joaat("call"), ...]
--     select [0xB841988C, depth, joaat("joey"), ...]
---------------------------------------------------------------------------
local function rename_contact()
    for _, label in JOEY_LABELS do
        local ok = call("VISE::_SET_TEXT_LABEL", "u32,buf->b", label, cstring(CJ_NAME))
        if not ok then log(string.format("could not rename text label 0x%08X", label)) end
    end
end

local phone_event = buffer.create(64)
local phone_last_event = ""
local phone_focus = 0
local phone_readable = true

local function watch_phone()
    if not phone_readable then return end
    buffer.fill(phone_event, 0, 0)
    local ok, found = call("UIEVENTS::EVENTS_UI_PEEK_MESSAGE", "u32,buf->b", PHONE_QUEUE, phone_event)
    if not ok then
        phone_readable = false
        log("phone events not readable: " .. tostring(found))
        return
    end
    if not found then
        phone_last_event = ""
        return
    end

    -- The same event stays in the queue for a few frames; only react when it changes.
    local raw = buffer.readstring(phone_event, 0, 24)
    if raw == phone_last_event then return end
    phone_last_event = raw

    local event = buffer.readu32(phone_event, 0)
    local id = buffer.readu32(phone_event, 8)
    if CFG.debug then
        log(string.format("phone event %08X %08X %08X", event, buffer.readu32(phone_event, 4), id))
    end
    if event == PHONE_EVENT_FOCUS then
        phone_focus = id
    elseif event == PHONE_EVENT_SELECT and id == PHONE_ID_JOEY and phone_focus == PHONE_ID_CALL then
        toggle("call to " .. CJ_NAME)
    end
end

---------------------------------------------------------------------------
-- Vehicle
---------------------------------------------------------------------------
local function current_vehicle(): any
    local ok_p, ped = call("PLAYER::GET_PLAYER_PED", "i32->h", 0)
    if not ok_p or not vise.native.handle_valid(ped) then return nil end
    local ok_v, veh = call("PED::GET_VEHICLE_PED_IS_USING", "h,b->h", ped, false)
    if not ok_v or not vise.native.handle_valid(veh) then return nil end
    local ok_e, exists = call("ENTITY::DOES_ENTITY_EXIST", "h->b", veh)
    if not ok_e or not exists then return nil end
    return veh
end

local function on_all_wheels(veh: any): boolean
    local ok, v = call("VEHICLE::IS_VEHICLE_ON_ALL_WHEELS", "h->b", veh)
    return ok and v == true
end

local function in_air(veh: any): boolean
    local ok_a, air = call("ENTITY::IS_ENTITY_IN_AIR", "h->b", veh)
    if ok_a and air then return true end
    local ok_h, h = call("ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND", "h->f32", veh)
    return ok_h and type(h) == "number" and h > 2.5
end

-- Pitch and yaw from the forward vector, roll from the entity rotation (radians).
local function read_orientation(veh: any): (boolean, number, number, number)
    local ok_f, fx, fy, fz = call("ENTITY::GET_ENTITY_FORWARD_VECTOR", "h->v3", veh)
    if not ok_f then return false, 0, 0, 0 end
    local pitch = math.asin(clamp(fz, -1.0, 1.0))
    local yaw = math.atan2(-fx, fy)
    local ok_r, _, roll = call("ENTITY::GET_ENTITY_ROTATION", "h,i32->v3", veh, ROT_ORDER)
    return true, pitch, yaw, if ok_r then roll else 0.0
end

-- Air drag is chosen so that full throttle ends at the car's own top speed (times air_top_speed).
local function prepare_flight(veh: any)
    local ok, vmax = call("VEHICLE::GET_VEHICLE_ESTIMATED_MAX_SPEED", "h->f32", veh)
    if ok and type(vmax) == "number" and vmax > 10 and vmax < 200 then
        local top = vmax * CFG.air_top_speed
        air_drag = CFG.accel / (top * top)
    else
        air_drag = CFG.fallback_drag
    end
end

---------------------------------------------------------------------------
-- Flight input: steer, nose up, throttle, brake
---------------------------------------------------------------------------
local function read_flight_input(veh: any): (number, number, number, number)
    local steer = clamp(stronger(key("D") - key("A"), control_value(INPUT.steer)), -1.0, 1.0)

    -- Stick back = nose up, like a plane (and like San Andreas).
    local keys_up = math.max(key("NUMPAD5"), key("DOWN")) - math.max(key("NUMPAD8"), key("UP"))
    local stick_up = control_value(INPUT.pitch)
    if CFG.invert_pitch then stick_up = -stick_up end
    local nose_up = stronger(keys_up, stick_up)

    local throttle = math.max(key("W"), control_value(INPUT.accelerate))
    local brake = math.max(key("S"), control_value(INPUT.brake))
    local ok_h, handbrake = call("VEHICLE::_IS_VEHICLE_HANDBRAKE_ON", "h->b", veh)
    if ok_h and handbrake == true then
        throttle, brake = 0.0, 1.0
    end
    return steer, nose_up, throttle, brake
end

---------------------------------------------------------------------------
-- Flight model. The script owns the car's rotation and velocity while it is airborne; gravity
-- still comes from the game. The idea is San Andreas: the car flies where its nose points.
---------------------------------------------------------------------------
local function fly(veh: any, dt: number, steer: number, nose_up: number, throttle: number, brake: number)
    local ok, pitch, yaw, roll = read_orientation(veh)
    if not ok then return end
    local ok_v, vx, vy, vz = call("ENTITY::GET_ENTITY_SPEED_VECTOR", "h,b->v3", veh, false)
    if not ok_v then return end

    local speed = math.sqrt(vx * vx + vy * vy + vz * vz)
    local path_pitch = if speed > 1.0 then math.asin(clamp(vz / speed, -1.0, 1.0)) else pitch

    -- Pitch with inertia. The nose also drifts towards the flight path, so a slow car noses down.
    pitch_vel += (nose_up * CFG.pitch_rate - pitch_vel) * math.min(1.0, CFG.pitch_smooth * dt)
    pitch += pitch_vel * dt
    local weathervane = CFG.weathervane * (1.0 - 0.75 * math.abs(nose_up))
    pitch += (path_pitch - pitch) * math.min(1.0, weathervane * dt)
    pitch = clamp(pitch, -CFG.max_pitch, CFG.max_pitch)

    -- Turning and banking. Slow cars turn a little less.
    local fx, fy, fz = -math.sin(yaw) * math.cos(pitch), math.cos(yaw) * math.cos(pitch), math.sin(pitch)
    local forward_speed = vx * fx + vy * fy + vz * fz
    local authority = clamp(forward_speed / CFG.hover_speed, 0.6, 1.0)
    yaw = wrap_pi(yaw - steer * CFG.yaw_rate * authority * dt)
    roll += (steer * CFG.bank_angle - roll) * math.min(1.0, 3.0 * dt)

    call("ENTITY::SET_ENTITY_ROTATION", "h,v3,i32,b->", veh, pitch, roll, yaw, ROT_ORDER, false)
    -- The script steers the rotation itself; leftover spin from collisions is removed.
    call("ENTITY::SET_ENTITY_ANGULAR_VELOCITY", "h,v3->", veh, 0.0, 0.0, 0.0)

    -- Forward vector after the turn.
    fx, fy, fz = -math.sin(yaw) * math.cos(pitch), math.cos(yaw) * math.cos(pitch), math.sin(pitch)

    -- The flight direction turns towards the nose gradually: momentum and sliding stay.
    local g = math.min(1.0, CFG.grip * dt)
    vx += (fx * speed - vx) * g
    vy += (fy * speed - vy) * g
    vz += (fz * speed - vz) * g

    -- Thrust and brake along the nose.
    local thrust = throttle * CFG.accel - brake * CFG.brake * (if forward_speed > 0 then 1 else 0)
    vx += fx * thrust * dt
    vy += fy * thrust * dt
    vz += fz * thrust * dt

    -- Lift grows with speed squared and with the angle between nose and flight path.
    local k = GRAVITY / (CFG.hover_speed * CFG.hover_speed)
    local angle_of_attack = clamp(pitch - path_pitch, -0.5, 0.5)
    local lift = math.max(0.0, forward_speed) ^ 2 * k * clamp(1.0 + CFG.aoa_lift * angle_of_attack, 0.0, 2.0)
    lift = math.min(lift, CFG.max_lift_g * GRAVITY) * math.cos(roll)
    vz += lift * dt

    -- Air drag.
    local d = 1.0 - math.min(0.5, air_drag * speed * dt)
    call("ENTITY::SET_ENTITY_VELOCITY", "h,v3->", veh, vx * d, vy * d, vz * d)
end

---------------------------------------------------------------------------
-- Music: a few seconds after take-off the radio goes off and the plugin fades the song in.
---------------------------------------------------------------------------
local music_on = false
local air_time, ground_time = 0.0, 0.0
local radio_vehicle: any = nil
local radio_was_on = false

local function radio_off(veh: any)
    if not CFG.radio_off then return end
    local ok, on = call("AUDIO::_GET_ENTITY_RADIO_IS_ON", "h,b->b", veh, false)
    radio_was_on = ok and on == true
    radio_vehicle = veh
    call("AUDIO::_TURN_ENTITY_RADIO_OFF", "h->", veh)
end

local function radio_restore()
    local veh = radio_vehicle
    radio_vehicle = nil
    if veh == nil or not radio_was_on then return end
    local ok, exists = call("ENTITY::DOES_ENTITY_EXIST", "h->b", veh)
    if ok and exists then call("AUDIO::_TURN_ENTITY_RADIO_ON", "h->", veh) end
end

local function set_music(on: boolean)
    if on == music_on then return end
    music_on = on
    vise.storage.set("music_on", on)
    if on then
        radio_off(radio_vehicle)
    else
        radio_restore()
    end
end

local function update_music(veh: any, dt: number)
    if not CFG.music or veh == nil then
        air_time, ground_time = 0.0, 0.0
        set_music(false)
        return
    end
    if flying then
        air_time += dt
        ground_time = 0.0
        if not music_on and air_time >= CFG.music_delay then
            radio_vehicle = veh
            set_music(true)
        end
    else
        air_time = 0.0
        if music_on then
            ground_time += dt
            if ground_time >= CFG.music_stop_delay then set_music(false) end
        end
    end
end

---------------------------------------------------------------------------
-- Main loop
---------------------------------------------------------------------------
local contact_renamed = false

local function stop_flying()
    flying = false
    set_flying_flag(false)
end

vise.on_tick(function(dt: number)
    dt = clamp(if dt > 0 then dt else 1 / 60, 0.001, 0.1)
    clock += dt

    check_combos()
    if not vise.native.available() then return end

    if CFG.cj_contact then
        if not contact_renamed then
            contact_renamed = true
            rename_contact()
        end
        watch_phone()
    end

    local veh = if enabled then current_vehicle() else nil
    update_music(veh, dt)
    if veh == nil then
        stop_flying()
        nitro_off()
        return
    end

    local ok_s, s = call("ENTITY::GET_ENTITY_SPEED", "h->f32", veh)
    local speed = if ok_s and type(s) == "number" then s else 0.0
    update_nitro(speed, flying, dt)

    local steer, nose_up, throttle, brake = read_flight_input(veh)

    if not flying then
        local takeoff = speed >= CFG.takeoff_speed and nose_up > 0.3
        if not takeoff and not in_air(veh) then return end -- normal driving, the game is in charge
        flying = true
        set_flying_flag(true)
        prepare_flight(veh)
        pitch_vel, land_timer = 0.0, 0.0
    end

    -- Landing: all four wheels down and no nose-up input for a moment.
    if on_all_wheels(veh) and nose_up <= 0.1 then
        land_timer += dt
        if land_timer >= CFG.land_delay then
            stop_flying()
            return
        end
    else
        land_timer = 0.0
    end

    fly(veh, dt, steer, nose_up, throttle, brake)
end)

log("loaded, cheat is OFF (call Carl Johnson / RIPAZHA / Ctrl+Shift+U / D-pad L,R,L,R,Down / in a car Right x3)")
