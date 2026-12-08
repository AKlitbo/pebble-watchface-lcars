# LCARS Stardate

<img src=".github/images/lcars-stardate/previews/stardate/classic.png" width="100" title="Stardate, Classic"> <img src=".github/images/lcars-stardate/previews/tactical/nemesis-blue.png" width="100" title="Tactical, Nemesis Blue"> <img src=".github/images/lcars-stardate/previews/engineering/lower-decks.png" width="100" title="Engineering, Lower Decks"> <img src=".github/images/lcars-stardate/previews/transporter/voyager.png" width="100" title="Transporter, Voyager"> <img src=".github/images/lcars-stardate/previews/klingon-engineering/klingon-replica.png" width="100" title="Klingon Engineering, Klingon"> <img src=".github/images/lcars-stardate/previews/klingon-transporter/klingon-replica.png" width="100" title="Klingon Transporter, Klingon"> <img src=".github/images/lcars-stardate/previews/romulan-stardate/romulan-replica.png" width="100" title="Romulan Stardate, Romulan"> <img src=".github/images/lcars-stardate/previews/romulan-engineering/romulan-replica.png" width="100" title="Romulan Engineering, Romulan">

An LCARS watchface for the Pebble Time 2. The time sits inside a *Star Trek* computer frame, with four ops panels below it for the readouts you pick, up to twelve on the Tactical layout, six beside a stacked clock on Engineering, Klingon Engineering, and Romulan Engineering, eight between two gauge rails on Transporter, or six between two slat gauges on Klingon Transporter and Romulan Transporter.

## Features

- The time in 12-hour, 24-hour, or Swatch Internet Time (.beats), and a stardate-style date on the STARDATE banner.
- Ten layouts: Stardate, with the big clock over four ops panels, Tactical, with the clock, the panels, and the date in three frames you can rearrange, Engineering, with the hours over the minutes beside six panels, Transporter, with the clock over eight panels between two gauge rails, Klingon Stardate, Klingon Engineering, and Klingon Transporter, my take on a Klingon computer terminal, and Romulan Stardate, Romulan Engineering, and Romulan Transporter, my take on a Romulan console.
- Ops panels, filled by dragging readouts onto a picture of the face.
- Readouts for your health, the watch and phone batteries, the sun, the moon, the weather, day counts, .beats, the Unix time, a second time zone, and your next alarm.
- Your coordinates, a bluetooth glyph, and an optional Quiet Time glyph on the rail, and a battery gauge in the top corner. Tactical shows the phone link and Quiet Time as LINK and QUIET pills that light up, Engineering and Transporter as blocks in their rails, whose cells fill with a reading you pick, and the Klingon and Romulan layouts as blocks at the ends of their foot.
- Fifteen frame themes, with an optional swap after dark or during Quiet Time, and the rail on either side.
- Optional buzzes on the hour and when the phone connects or drops.
- Animations you switch on one by one: the screen flashing red when the phone drops, a panel's bar blinking when its reading changes, the bars, charts, and clock coming in as you look at the watch, and the digits blinking or scanning in each minute.

## Installation

1. **Install LCARS Stardate.** Download `lcars-stardate-emery-<version>.pbw` from [Releases](https://github.com/AKlitbo/pebble-watchface-lcars/releases) and open it with the Pebble app on your phone. It runs on the Pebble Time 2 (Emery) only, with watch firmware 4.44.3 or later.
2. **Allow Its Permissions** when the Pebble app asks, as [Permissions](#permissions) covers.
3. **Set Up the Weather.** Enable Phone GPS is off on a new install, so pick a Manual Location or turn GPS on.
4. **Turn Plugins On** to use a weather plugin or the Phone Battery readout. In the Pebble app, go to Settings, Plugins, and turn on Plugins / permissions preview, then pick Pebble App: Preferred Source as the Data Source. Everything else works with plugins off.
5. **Pick Your Readouts** under Ops Panels on the settings page.

## Configuration

Open LCARS Stardate's settings in the Pebble app.

### Appearance

| Setting | What It Does |
| :-- | :-- |
| Layout | Stardate, the default, draws the big clock over four panels. Tactical puts the clock in the top frame, four panels between the elbows, and the date in the bottom frame, and the clock and the date can move or give way to panels. Its two pills, LINK and QUIET, light up when the phone is connected and during Quiet Time, in place of the glyphs. Engineering stacks the hours over the minutes beside a column of six panels, and its rail is a power core whose cells light with the battery or another reading, over LINK and QUIET blocks that light when the phone is connected and during Quiet Time. Transporter puts the clock in a frame of its own, with the date as its title, over eight panels between two rails, each a gauge of its own, with LINK and QUIET blocks at their feet. Klingon Stardate, Klingon Engineering, and Klingon Transporter are my take on a Klingon computer terminal, with triangles and cut corners in place of elbows and pills. Klingon Stardate puts the date at the top over the clock in a hexagon and Stardate's four panels, with edges drawn after Chang's targeting display and a battery ladder in the corner by the date. Klingon Engineering stacks the hours over the minutes in a tall hexagon beside Engineering's six panels, with its power core as a slat gauge, and Klingon Transporter puts the clock in a hexagon over six panels between two slat gauges. All three have LINK and QUIET blocks at the ends of their foot. Their first theme is Klingon, its own reds and amber, and every other theme works on them too. Romulan Stardate, Romulan Engineering, and Romulan Transporter are my take on a Romulan console, with thin doubled lines, stepped edges, and slanted tiles, after the Valdore's panels and the warbird's location console. They follow the three Klingon layouts, with the battery as a row of tiles beside the clock on Romulan Stardate and the date on a teal tile at the top of the other two. Their first theme is Romulan, its own teals and greens, and every other theme works on them too. |
| Bar Labels | Left, the default, or Right, for which end of each bar its word sits at. |
| Frame Theme | The frame's colour scheme, from fifteen. Classic by default. |
| Theme Mode | Fixed, the default, keeps the Frame Theme. Day / Night / Quiet can swap in another after dark or during Quiet Time. |
| Use Night Theme and Night Theme | Wears the Night Theme from sunset to sunrise. Off by default. |
| Use Quiet Time Theme and Quiet Time Theme | Wears the Quiet Time Theme during Quiet Time, even at night. Off by default. |

### Layout Settings

Each layout has a section of its own, which shows while that layout is picked.

| Setting | What It Does |
| :-- | :-- |
| Mirrored | Runs the rail down the right, and your panels keep their places. Stardate, Tactical, and Engineering each have their own, Klingon Stardate and Romulan Stardate share Stardate's, and Klingon Engineering and Romulan Engineering share Engineering's. Off by default. |
| Show Connection Icon | Stardate only. The bluetooth glyph on the rail, slashed when the phone drops. On by default. |
| Show Quiet Time Icon | Stardate only. A muted speaker on the rail during Quiet Time. Off by default. |
| Power Core | What Engineering's rail fills with. The battery by default, or the phone's battery, a daily goal, the hour, day, week, or year, the daylight, the moon, the UV index, .beats, or the next alarm. A word over the core's reading says which. |
| Left Gauge and Right Gauge | What each of Transporter's rails and the slat gauges of Klingon Transporter and Romulan Transporter fills with, from the same list. The battery and the step goal by default. |

### Ops Panels

| Setting | What It Does |
| :-- | :-- |
| The Panel Builder | Drag a readout onto a panel, or one panel onto another to swap them. It shows the panels of the layout picked above, and each layout keeps its own, though Romulan Transporter shares Klingon Transporter's six. Default puts back the layout's starting panels, and on Tactical, Engineering, Transporter, and Klingon Transporter the Activity, Weather, Data, Sleep, and Creator buttons fill them with a ready-made arrangement. Clear empties them. A panel that needs a plugin your phone cannot use says so under the face. |

### Animations

| Setting | What It Does |
| :-- | :-- |
| Animations | Turns every animation below on or off at once. On by default. |
| Red Alert | The whole screen flashes red three times when the phone drops. On by default. |
| Panel Blink | A panel's bar blinks twice when new weather lands, the next event changes, or you meet a goal. On by default. |
| Play On | What fills in the bars and grows the charts. Opening the Face, the default, or that and a Flick of the Wrist, or that and Raise to Look, which checks your wrist twice a second. |
| How Often | Every Time, the default, or at most every 15 minutes or once an hour. |
| Bars Fill In | Goal bars, progress bars, and the rail gauges sweep out from empty. On by default. |
| Charts Grow | The steps and heart rate charts grow up in a wave. On by default. |
| Transporter Beam | The clock beams in out of a sparkle. On by default. |
| Minute Change | What the digits that just changed do each minute. Off, the default, Blink, which flashes them in the theme's accent, or Scan, which wipes them in from the top. |
| Rest on Low Battery | Skips every animation at 20% or under while off the charger. On by default. |

### Bluetooth

| Setting | What It Does |
| :-- | :-- |
| Vibrate on Connect and Vibrate on Disconnect | A Short, Long, or Double buzz when the phone reconnects or drops. None by default. |

### Clock

| Setting | What It Does |
| :-- | :-- |
| Date Format | How the banner writes the date, such as 2026.0618, the default, or THU 18 JUN. The .beat formats add .beats to the date. |
| Time Format | System Default, the default, 12-hour, 24-hour, or .beats. |
| Alternate Time Zone | The time on the Alternate Time Zone panel. Search a city, or type UTC or an offset like UTC+05:30. |
| Hourly Vibration | A Short, Long, or Double buzz on the hour, except during Quiet Time. None by default. |

### Health

| Setting | What It Does |
| :-- | :-- |
| Steps Readout | Steps, the default, or the distance walked in miles or kilometres. |
| Step, Distance, Calorie, Activity, and Sleep Goals | The daily goals the goal bars measure against. 10,000 steps, 5 km, 2000 kcal, 30 active minutes, and 8 hours by default. |
| Distance Unit | Kilometres or miles, for the Distance Goal Bar. It starts on your Steps Readout's unit, so miles when your steps show miles and kilometres otherwise. |
| Goal Met Vibration | A buzz the first time each day you reach your step, distance, calorie, or activity goal, except during Quiet Time. Short, Long, Double, or Custom, which plays the Custom Vibration Pattern you type. None by default. |

### Weather

| Setting | What It Does |
| :-- | :-- |
| Temperature Unit | Celsius, the default, or Fahrenheit. |
| Wind Speed Unit | km/h, the default, mph, knots, or m/s. |
| Data Source | Where the weather comes from, as [Weather Sources](#weather-sources) covers. Open-Meteo by default, or the plugin on a new install while one serves the weather. |
| API Key | Your OpenWeatherMap or WeatherAPI.com key. Each source keeps its own. |

### Location Settings

| Setting | What It Does |
| :-- | :-- |
| Enable Phone GPS | The phone looks up where you are for the weather. Off by default. |
| Fallback to Manual Location | Uses the Manual Location when GPS cannot find you. On by default. |
| Manual Location | The city the weather is for when GPS is off or cannot find you. |

**Plugins This Face Supports.** A closed panel at the foot of the page lists the weather plugins tested with LCARS Stardate and marks the ones on your phone.

## Permissions

The Pebble app asks for these while Plugins / permissions preview is on. None is required, so allow only what your weather source uses.

- **Location:** for Enable Phone GPS and for a weather plugin. Without it, a plugin's weather reads NO PERMISSION.
- **Internet for `open-meteo.com`:** for Open-Meteo, what the other sources leave out, and the searches on the settings page.
- **Internet for `openweathermap.org` and `weatherapi.com`:** only while that one is your Data Source.
- **Health:** for the heart rate, steps, calorie, sleep, and goal panels.

## Panels

Each panel's bar carries an LCARS word, such as VITALS for the heart rate, and the settings page shows it beside each readout's name. Each panel shows as it looks on the LCARS layouts, then on the Klingon ones under it. The previews at the top are just four picks each, so mix them however you like.

### Readouts

Any of these can go in any panel.

| | | | | | | |
|:--:|:--:|:--:|:--:|:--:|:--:|:--:|
| **Heart Rate**<br>![](resources/thumbnails/heart-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/heart-slot.png) | **Steps / Distance**<br>![](resources/thumbnails/steps-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/steps-slot.png) | **Battery**<br>![](resources/thumbnails/battery-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/battery-slot.png) | **Calories**<br>![](resources/thumbnails/calories-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/calories-slot.png) | **Sleep**<br>![](resources/thumbnails/sleep-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/sleep-slot.png) | **Active Minutes**<br>![](resources/thumbnails/active-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/active-slot.png) | **Moon Phase %**<br>![](resources/thumbnails/moon-pct-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/moon-pct-slot.png) |
| **Moon Phase Name**<br>![](resources/thumbnails/moon-phase-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/moon-phase-slot.png) | **Next Full / New Moon**<br>![](resources/thumbnails/moon-next-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/moon-next-slot.png) | **Sunrise**<br>![](resources/thumbnails/sunrise-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/sunrise-slot.png) | **Sunset**<br>![](resources/thumbnails/sunset-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/sunset-slot.png) | **Length of Day**<br>![](resources/thumbnails/daylight-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/daylight-slot.png) | **Countdown to Sunrise / Sunset**<br>![](resources/thumbnails/sun-next-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/sun-next-slot.png) | **Humidity**<br>![](resources/thumbnails/humidity-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/humidity-slot.png) |
| **Wind**<br>![](resources/thumbnails/wind-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/wind-slot.png) | **UV Index**<br>![](resources/thumbnails/uv-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/uv-slot.png) | **High / Low Temperature**<br>![](resources/thumbnails/hilo-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/hilo-slot.png) | **Julian Date**<br>![](resources/thumbnails/julian-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/julian-slot.png) | **Day of Year**<br>![](resources/thumbnails/day-of-year-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/day-of-year-slot.png) | **Week Number**<br>![](resources/thumbnails/week-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/week-slot.png) | **Temperature**<br>![](resources/thumbnails/temp-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/temp-slot.png) |
| **Conditions**<br>![](resources/thumbnails/conditions-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/conditions-slot.png) | **Epoch Clock**<br>![](resources/thumbnails/epoch-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/epoch-slot.png) | **Swatch Beats**<br>![](resources/thumbnails/beats-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/beats-slot.png) | **Alternate Time Zone**<br>![](resources/thumbnails/zone1-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/zone1-slot.png) | **Next Alarm**<br>![](resources/thumbnails/alarm-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/alarm-slot.png) | **Hour Progress**<br>![](resources/thumbnails/hour-progress-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/hour-progress-slot.png) | **Day Progress**<br>![](resources/thumbnails/day-progress-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/day-progress-slot.png) |
| **Week Progress**<br>![](resources/thumbnails/week-progress-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/week-progress-slot.png) | **Year Progress**<br>![](resources/thumbnails/year-progress-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/year-progress-slot.png) | **Precipitation**<br>![](resources/thumbnails/precip-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/precip-slot.png) | **Feels Like**<br>![](resources/thumbnails/feels-like-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/feels-like-slot.png) | **Pressure**<br>![](resources/thumbnails/pressure-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/pressure-slot.png) | **Dew Point**<br>![](resources/thumbnails/dew-point-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/dew-point-slot.png) | **Days Left**<br>![](resources/thumbnails/days-left-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/days-left-slot.png) |
| **Weeks Left**<br>![](resources/thumbnails/weeks-left-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/weeks-left-slot.png) | **Weekday Dots**<br>![](resources/thumbnails/weekday-dots-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/weekday-dots-slot.png) | **Phone Battery**<br>![](resources/thumbnails/phone-battery-slot.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/phone-battery-slot.png) | | | | |

Alternate Time Zone labels its bar with the city you pick, and reads ZONE 1 until you pick one. The week readouts start the week on Monday. Weekday Dots lights today among the seven days.

### Tall Panels

These fill the top and bottom panels of a column in a grid. They go in either column, so two can sit side by side, and each one's name on the settings page ends in Block.

| | | | | |
|:--:|:--:|:--:|:--:|:--:|
| **Sensors Block**<br>![](resources/thumbnails/sensors-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/sensors-tall.png) | **Step Goal Block**<br>![](resources/thumbnails/step-goal-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/step-goal-block-tall.png) | **Distance Goal Block**<br>![](resources/thumbnails/distance-goal-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/distance-goal-block-tall.png) | **Calorie Goal Block**<br>![](resources/thumbnails/calorie-goal-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/calorie-goal-block-tall.png) | **Active Minutes Goal Block**<br>![](resources/thumbnails/active-goal-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/active-goal-block-tall.png) |
| **Sleep Goal Block**<br>![](resources/thumbnails/sleep-goal-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/sleep-goal-block-tall.png) | **Heart Rate Block**<br>![](resources/thumbnails/heart-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/heart-block-tall.png) | **Steps by the Hour Block**<br>![](resources/thumbnails/steps-hours-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/steps-hours-block-tall.png) | **Heart Rate by the Hour Block**<br>![](resources/thumbnails/heart-hours-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/heart-hours-block-tall.png) | **Battery Block**<br>![](resources/thumbnails/battery-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/battery-block-tall.png) |
| **Next Alarm Block**<br>![](resources/thumbnails/alarm-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/alarm-block-tall.png) | **Swatch Beats Block**<br>![](resources/thumbnails/beats-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/beats-block-tall.png) | **Countdown to Sunrise / Sunset Block**<br>![](resources/thumbnails/sun-next-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/sun-next-block-tall.png) | **Daylight Block**<br>![](resources/thumbnails/daylight-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/daylight-block-tall.png) | **Moon Block**<br>![](resources/thumbnails/moon-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/moon-block-tall.png) |
| **UV Index Block**<br>![](resources/thumbnails/uv-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/uv-block-tall.png) | **Hour Progress Block**<br>![](resources/thumbnails/hour-progress-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/hour-progress-block-tall.png) | **Day Progress Block**<br>![](resources/thumbnails/day-progress-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/day-progress-block-tall.png) | **Week Progress Block**<br>![](resources/thumbnails/week-progress-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/week-progress-block-tall.png) | **Year Progress Block**<br>![](resources/thumbnails/year-progress-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/year-progress-block-tall.png) |
| **Next Event Block**<br>![](resources/thumbnails/event-block-tall.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/event-block-tall.png) | | | | |

The Sensors Block shows the weather glyph, the conditions, and a bigger temperature. The goal blocks show today's reading over your daily goal. The Heart Rate Block's bar shows where the reading sits in today's range, and the Next Alarm Block's fills over the day before it rings. The Countdown to Sunrise / Sunset Block's bar reads DAWN IN or DUSK IN.

### Wide Panels

These fill a row, the top or the bottom.

| | | |
|:--:|:--:|:--:|
| **Daylight Bar**<br>![](resources/thumbnails/daylight-bar-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/daylight-bar-wide.png) | **Steps by the Hour**<br>![](resources/thumbnails/steps-hours-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/steps-hours-wide.png) | **Heart Rate by the Hour**<br>![](resources/thumbnails/heart-hours-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/heart-hours-wide.png) |
| **Now Playing**<br>![](resources/thumbnails/music-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/music-wide.png) | **Next Event**<br>![](resources/thumbnails/event-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/event-wide.png) | **Hour Progress Bar**<br>![](resources/thumbnails/hour-progress-bar-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/hour-progress-bar-wide.png) |
| **Day Progress Bar**<br>![](resources/thumbnails/day-progress-bar-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/day-progress-bar-wide.png) | **Week Progress Bar**<br>![](resources/thumbnails/week-progress-bar-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/week-progress-bar-wide.png) | **Year Progress Bar**<br>![](resources/thumbnails/year-progress-bar-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/year-progress-bar-wide.png) |
| **UV Index Bar**<br>![](resources/thumbnails/uv-bar-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/uv-bar-wide.png) | **Moon Phase and Countdown**<br>![](resources/thumbnails/moon-wide-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/moon-wide-wide.png) | **Next Alarm and Countdown**<br>![](resources/thumbnails/alarm-wide-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/alarm-wide-wide.png) |
| **Swatch Beats Bar**<br>![](resources/thumbnails/beats-bar-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/beats-bar-wide.png) | **Step Goal Bar**<br>![](resources/thumbnails/step-goal-bar-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/step-goal-bar-wide.png) | **Distance Goal Bar**<br>![](resources/thumbnails/distance-goal-bar-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/distance-goal-bar-wide.png) |
| **Calorie Goal Bar**<br>![](resources/thumbnails/calorie-goal-bar-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/calorie-goal-bar-wide.png) | **Active Minutes Goal Bar**<br>![](resources/thumbnails/active-goal-bar-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/active-goal-bar-wide.png) | **Sleep Goal Bar**<br>![](resources/thumbnails/sleep-goal-bar-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/sleep-goal-bar-wide.png) |
| **Next Sunrise / Sunset and Countdown**<br>![](resources/thumbnails/sun-next-wide-wide.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/sun-next-wide-wide.png) | **Compact Clock**<br>![](resources/thumbnails/clock-compact-wide.png) | **Compact Date (STARDATE)**<br>![](resources/thumbnails/stardate-compact-wide.png) |

After dark the Daylight Bar fills towards the next sunrise in the bar's end colour. Now Playing needs a Pebble app music plugin. The goal bars show today's reading and your daily goal. The Moon Phase and Countdown bar shows how much of the moon is lit, and the Next Alarm and Countdown bar fills over the day before it rings. The Next Sunrise / Sunset bar reads DAWN IN or DUSK IN.

### Full Panels

These fill all four panels of a grid. Clock and Date only go on Tactical, once each, and so do their compact versions under Wide Panels, which count as the same clock and date.

| | | |
|:--:|:--:|:--:|
| **Now Playing with Art**<br>![](resources/thumbnails/music-art-full.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/music-art-full.png) | **Agenda**<br>![](resources/thumbnails/agenda-full.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/agenda-full.png) | **Heart Rate Today**<br>![](resources/thumbnails/heart-today-full.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/heart-today-full.png) |
| **Steps Today**<br>![](resources/thumbnails/steps-today-full.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/steps-today-full.png) | **Hourly Forecast Board**<br>![](resources/thumbnails/forecast-hourly-full.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/forecast-hourly-full.png) | **4-Day Forecast Board**<br>![](resources/thumbnails/forecast-daily-full.png)<br>![](.github/images/lcars-stardate/thumbnails-klingon/forecast-daily-full.png) |
| **Clock**<br>![](resources/thumbnails/clock-full.png) | **Date (STARDATE)**<br>![](resources/thumbnails/stardate-full.png) | |

Heart Rate Today shows the day's high, average, and low beside your heart rate now. Steps Today shows the total, your busiest hour, this hour, and your active minutes. The Agenda shows your next few calendar events.

## Themes

| | | | | |
|:--:|:--:|:--:|:--:|:--:|
| **Classic**<br><img src=".github/images/lcars-stardate/theme_classic.gif" width="75"> | **Nemesis Blue**<br><img src=".github/images/lcars-stardate/theme_nemesis-blue.gif" width="75"> | **Classic Mono**<br><img src=".github/images/lcars-stardate/theme_mono.gif" width="75"> | **Voyager**<br><img src=".github/images/lcars-stardate/theme_voyager.gif" width="75"> | **Voyager Mono**<br><img src=".github/images/lcars-stardate/theme_voyager-mono.gif" width="75"> |
| **Lower Decks**<br><img src=".github/images/lcars-stardate/theme_lower-decks.gif" width="75"> | **Lower Decks Mono**<br><img src=".github/images/lcars-stardate/theme_lower-decks-mono.gif" width="75"> | **Lower Decks PADD**<br><img src=".github/images/lcars-stardate/theme_lower-decks-padd.gif" width="75"> | **Lower Decks PADD Mono**<br><img src=".github/images/lcars-stardate/theme_lower-decks-padd-mono.gif" width="75"> | **Deep Space Nine**<br><img src=".github/images/lcars-stardate/theme_deep-space-nine.gif" width="75"> |
| **Defiant**<br><img src=".github/images/lcars-stardate/theme_defiant.gif" width="75"> | **Borg Replica**<br><img src=".github/images/lcars-stardate/theme_borg-replica.gif" width="75"> | **Klingon Replica**<br><img src=".github/images/lcars-stardate/theme_klingon-replica.gif" width="75"> | **Cardassian Replica**<br><img src=".github/images/lcars-stardate/theme_cardassian-replica.gif" width="75"> | **Romulan Replica**<br><img src=".github/images/lcars-stardate/theme_romulan-replica.gif" width="75"> |

## Weather Sources

- **Pebble App: Preferred Source:** the weather plugin you prefer in the Pebble app, such as its own Weather or Weather Enhanced. It needs plugins turned on.
- **Open-Meteo:** free, with no account or key.
- **OpenWeatherMap** and **WeatherAPI.com:** free tiers, each needing an account and an API key.

> [!WARNING]
> LCARS Stardate does not need plugins today. If plugins ever become the default in the Pebble app, its own sources may be removed, and the weather would need a plugin.

**From a Plugin.** The weather follows the Pebble app's first weather location and its units, so the face hides its own unit and location settings. The coordinates on the left rail need a plugin that sends them, such as Weather Enhanced.

**From a Fetch.** OpenWeatherMap's free tier has no UV index or high and low, so the phone fills those from Open-Meteo. With Enable Phone GPS on, the weather is for where the phone is, and otherwise for the Manual Location.

**When It Refreshes.** Every 30 minutes, and straight away after you save a weather setting. The watch keeps the last good reading while a fetch fails.

## Known Limitations

- With the plugin picked and plugins turned off in the Pebble app, the weather reads NO PLUGIN until they are back on.
- Until the weather brings a sunrise and sunset, Day / Night / Quiet counts night as 6 PM to 6 AM.
- Sunrise, Sunset, Next Alarm, and Alternate Time Zone always read in 24-hour time, since an AM or PM has no room beside the glyph.
- A panel's bar holds nine characters, so Alternate Time Zone shows the first nine letters of a longer city name.

## Credits

- **LCARS Design:** The Starfleet frames are traced from the LCARS Inspired Website Template by [TheLCARS.com](https://www.thelcars.com), with modifications. The Klingon and Romulan frames are my own.
- **Typography:** [Antonio](https://fonts.google.com/specimen/Antonio).
- **Glyphs:** Heart, step, thermometer, UV, spark, fire, snooze, late, calendar, globe, alarm, and volume icons from [UXWing](https://uxwing.com).
- **Weather Icons:** [Erik Flowers](https://github.com/erikflowers/weather-icons), for the weather, the sun, humidity, wind, and the moon phases.
- **Bluetooth Icons:** Bluetooth on and slash icons from [SVG Repo](https://www.svgrepo.com).
- **Weather Data:** [Open-Meteo](https://open-meteo.com), under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Weather data © [OpenWeather](https://openweathermap.org). Powered by [WeatherAPI.com](https://www.weatherapi.com).
- **Built With:** [Pebble SDK](https://developer.repebble.com) and [Clay](https://github.com/pebble-dev/clay).

The licences these come under are in [NOTICES](NOTICES.md).

## Changelog

Each release is in [CHANGELOG.md](CHANGELOG.md), and its notes on [Releases](https://github.com/AKlitbo/pebble-watchface-lcars/releases) are that version's entry. Releases up to 1.11.0 first came out from my [pebble-watchfaces](https://github.com/AKlitbo/pebble-watchfaces) repository, so they show the date I copied them here, and each note opens with its real date.

## Bugs and Requests

Please open bugs and requests in [pebble-watchfaces](https://github.com/AKlitbo/pebble-watchfaces/issues), where I keep the issues for all my faces.

## Building It Yourself

You need [`paf`](https://github.com/AKlitbo/pebble-app-framework-cli#install) and the Pebble SDK. I run everything from WSL, since the build needs the SDK and `paf sync` installs `node_modules` for whichever system runs it. `paf doctor` tells you if anything is missing.

```sh
paf sync                                     # fills paf/ from the framework tag in paf.config.json and installs node_modules
paf build lcars-stardate [--clean]           # the .pbw, into targets/lcars-stardate/build/, from WSL with the Pebble SDK installed
paf gen lcars-stardate all                   # every generator: the Clay components, icons, thumbnails, and theme previews
paf gen lcars-stardate <kind>                # one of clay, icons, thumbnails, or theme-previews
npm run gen:frames                           # packs the frame tables in src/frames into resources/data/frames.g.bin, from WSL
paf tool lcars-stardate clay-preview         # the settings page in a browser, from the dev plugin
paf tool lcars-stardate tap-walk             # screenshot every state of the dev walk, from WSL
```

CI runs these checks, and so do I before I push:

```sh
paf test
paf lint [--fix]                             # the house style, from the code-style plugin
paf format --check                           # the CSS, JSON, and YAML formatting
paf typecheck
paf check                                    # the Clay components, icons, thumbnails, and theme previews are still current
```

`paf pin lcars-stardate <tag>` moves the face to another framework release and prints the breaking changes between the two tags.

Never edit a file with `.g.` in its name by hand. Rerun the matching `paf gen lcars-stardate <kind>`, and `paf check` says which one is out of date. `frames.g.bin` comes from `npm run gen:frames` instead, and `paf test` fails when it's out of date.

### Project Structure

* **`pebble.appinfo.json`**: the face's identity (uuid, version, message keys, resources).
* **`src/`**: `src/c/` is the watch code, `src/pkjs/` the settings page and the phone side, `src/data/` the starting layout the settings page offers, and `src/frames/` every frame as tables of shapes in C, in a folder for each of Starfleet, Klingon, and Romulan.
* **`resources/`**: the fonts, icons, Clay thumbnails, and the frame tables packed into `data/frames.g.bin`.
* **`tools/frame-render/`**: the packer `npm run gen:frames` runs, and a tool that draws every frame on the computer.
* **`config/`**: the face's test and typecheck setup. The lint comes from the framework's `code-style` plugin.
* **`paf/`**: the shared [framework](https://github.com/AKlitbo/pebble-app-framework), filled by `paf sync` from the tag in `paf.config.json` and gitignored. `paf.config.json` also lists the plugins the face uses.
* **`targets/<target>/`**: the build sandbox waf runs in, generated and gitignored.
* **`vendor/`**: the third-party source SVGs the icons render from (gitignored, see [Third-Party Assets](#third-party-assets)).

## How I Release It

I push a `lcars-stardate-v<version>` tag, and [release.yml](.github/workflows/release.yml) builds the face, takes the notes from the matching [changelog](CHANGELOG.md) section, and publishes the `.pbw`.

```sh
# date the [1.16.0] heading in CHANGELOG.md first, then
git tag lcars-stardate-v1.16.0
git push origin lcars-stardate-v1.16.0
```

The workflow first checks that the tag matches `version` in `pebble.appinfo.json`, the changelog entry is dated, the tag isn't already released, and `paf/` holds a released framework.

---

## Third-Party Assets

The repo holds the fonts and the icon PNGs, each under its own licence, listed in [NOTICES](NOTICES.md). The SVGs behind the icons aren't mine to share, so they aren't in the repo. To regenerate the icons, download them into `vendor/weather-icons/`, `vendor/uxwing/`, and `vendor/svgrepo/`. The Starfleet frames were designed on the LCARS template from [TheLCARS.com](https://www.thelcars.com). Please visit the site and support its creator.

## Licence

**Source Code:** © 2026 Andrew Klitbo (Null Syntax). I release it under the [PolyForm Noncommercial License 1.0.0](LICENSE), which keeps it in line with the noncommercial LCARS assets and the *Star Trek* fan project guidelines. The shared framework in `paf/` is dual-licensed, and I use it under the PolyForm option.

You can use, change, fork, and share it for anything **noncommercial**, such as personal use, hobby projects, or study. See [LICENSE](LICENSE) for the full terms.

## Disclaimer

**LCARS Stardate** is a noncommercial fan project. *Star Trek*, LCARS, and related marks are trademarks of CBS / Paramount Global. This project is not affiliated with, endorsed by, or sponsored by CBS or Paramount.

## AI Training Notice

This repository and its contents are **not permitted to be used for training, fine-tuning, or evaluation of artificial intelligence or machine learning models**, including large language models. This includes use via scraping, dataset construction, or inclusion in training corpora.

No consent is granted for such use.
