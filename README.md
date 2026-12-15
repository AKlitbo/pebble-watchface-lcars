# LCARS Stardate

<img src=".github/images/lcars-stardate/previews/stardate/classic.png" width="100" title="Stardate, Classic"> <img src=".github/images/lcars-stardate/previews/tactical/nemesis-blue.png" width="100" title="Tactical, Nemesis Blue"> <img src=".github/images/lcars-stardate/previews/engineering/lower-decks.png" width="100" title="Engineering, Lower Decks"> <img src=".github/images/lcars-stardate/previews/transporter/voyager.png" width="100" title="Transporter, Voyager"> <img src=".github/images/lcars-stardate/previews/klingon-stardate/klingon-replica.png" width="100" title="Klingon Stardate, Klingon"> <img src=".github/images/lcars-stardate/previews/klingon-tactical/klingon-replica.png" width="100" title="Klingon Tactical, Klingon"> <img src=".github/images/lcars-stardate/previews/klingon-engineering/klingon-replica.png" width="100" title="Klingon Engineering, Klingon"> <img src=".github/images/lcars-stardate/previews/klingon-transporter/klingon-replica.png" width="100" title="Klingon Transporter, Klingon"> <img src=".github/images/lcars-stardate/previews/romulan-stardate/romulan-replica.png" width="100" title="Romulan Stardate, Romulan"> <img src=".github/images/lcars-stardate/previews/romulan-tactical/romulan-replica.png" width="100" title="Romulan Tactical, Romulan"> <img src=".github/images/lcars-stardate/previews/romulan-engineering/romulan-replica.png" width="100" title="Romulan Engineering, Romulan"> <img src=".github/images/lcars-stardate/previews/romulan-transporter/romulan-replica.png" width="100" title="Romulan Transporter, Romulan">

<img src=".github/images/lcars-stardate/previews-round/stardate/classic.png" width="100" title="Stardate, Classic"> <img src=".github/images/lcars-stardate/previews-round/tactical/nemesis-blue.png" width="100" title="Tactical, Nemesis Blue"> <img src=".github/images/lcars-stardate/previews-round/engineering/lower-decks.png" width="100" title="Engineering, Lower Decks"> <img src=".github/images/lcars-stardate/previews-round/transporter/voyager.png" width="100" title="Transporter, Voyager"> <img src=".github/images/lcars-stardate/previews-round/orbit/deep-space-nine.png" width="100" title="Orbit, Deep Space Nine"> <img src=".github/images/lcars-stardate/previews-round/klingon-stardate/klingon-replica.png" width="100" title="Klingon Stardate, Klingon"> <img src=".github/images/lcars-stardate/previews-round/klingon-tactical/klingon-replica.png" width="100" title="Klingon Tactical, Klingon"> <img src=".github/images/lcars-stardate/previews-round/klingon-engineering/klingon-replica.png" width="100" title="Klingon Engineering, Klingon"> <img src=".github/images/lcars-stardate/previews-round/klingon-transporter/klingon-replica.png" width="100" title="Klingon Transporter, Klingon"> <img src=".github/images/lcars-stardate/previews-round/klingon-orbit/klingon-replica.png" width="100" title="Klingon Orbit, Klingon"> <img src=".github/images/lcars-stardate/previews-round/romulan-stardate/romulan-replica.png" width="100" title="Romulan Stardate, Romulan"> <img src=".github/images/lcars-stardate/previews-round/romulan-tactical/romulan-replica.png" width="100" title="Romulan Tactical, Romulan"> <img src=".github/images/lcars-stardate/previews-round/romulan-engineering/romulan-replica.png" width="100" title="Romulan Engineering, Romulan"> <img src=".github/images/lcars-stardate/previews-round/romulan-transporter/romulan-replica.png" width="100" title="Romulan Transporter, Romulan"> <img src=".github/images/lcars-stardate/previews-round/romulan-orbit/romulan-replica.png" width="100" title="Romulan Orbit, Romulan">

An LCARS watchface for the Pebble Time 2 and the Pebble Round 2. The time sits inside a *Star Trek* computer frame, beside ops panels that show the readouts you pick.

## Features

- The time in 12-hour, 24-hour, or Swatch Internet Time (.beats), and a stardate-style date on the STARDATE banner.
- Stardate, Tactical, Engineering, and Transporter layouts, plus Klingon and Romulan takes on all four.
- Orbit, an analog layout for the Pebble Round 2 in all three styles. The minutes and hours fill two rings, and a block carries each number.
- Ops panels, filled by dragging readouts onto a picture of the face.
- Readouts for your health, the watch and phone batteries, the sun, the moon, the weather, day counts, .beats, the Unix time, a second time zone, your next alarm, and stock and crypto quotes.
- Your coordinates, a battery gauge, and lights for the phone link and Quiet Time.
- Fifteen frame themes and the rail on either side.
- Five saved setups, one of which can take over at night and one during Quiet Time.
- An optional buzz when the phone reconnects. For a buzz on the hour or when the phone drops, turn on Hourly Notice or On Disconnect in the watch's Settings, under Sounds & Haptics or Vibrations.
- Animations you switch on one by one, such as a red alert when the phone drops and bars that fill in as you look at the watch.

## Installation

1. **Install LCARS Stardate.** Download `lcars-stardate-<version>.pbw` from [Releases](https://github.com/AKlitbo/pebble-watchface-lcars/releases) and open it with the Pebble app on your phone. It runs on the Pebble Time 2 (Emery) and the Pebble Round 2 (Gabbro), with watch firmware 4.44.3 or later.
2. **Allow Its Permissions** when the Pebble app asks, as [Permissions](#permissions) covers.
3. **Set Up the Weather.** Enable Phone GPS is off on a new install, so pick a Manual Location or turn GPS on.
4. **Turn Plugins On** to use a weather plugin, the calendar panels, the Phone Battery readout, or the stock and crypto panels. In the Pebble app, go to Settings, Plugins, and turn on Plugins / permissions preview. For a weather plugin, pick Pebble App: Preferred Source as the Data Source. Everything else works with plugins off.
5. **Pick Your Readouts** under Ops Panels on the settings page.

## Configuration

Open LCARS Stardate's settings in the Pebble app.

### Appearance

| Setting | What It Does |
| :-- | :-- |
| Layout | Stardate, the default, puts the big clock over four panels. Tactical splits the clock, the panels, and the date into frames you can rearrange, for up to twelve panels. Engineering stacks the hours over the minutes beside six panels. Transporter puts the clock over eight panels between two gauges. Orbit, only on the Pebble Round 2, puts the time on two rings around four panels. The Klingon and Romulan layouts are my takes on each of them, with six panels on their Transporters. Each comes with its own Klingon or Romulan theme and works with every other theme. |
| Bar Labels | Which end of each bar its word sits at. Left by default. |
| Frame Theme | The frame's colour scheme, from fifteen. Classic by default. |

### Layout Settings

Each layout's section shows while that layout is picked.

| Setting | What It Does |
| :-- | :-- |
| Mirrored | Runs the rail down the right, with your panels in the same places. Stardate, Tactical, and Engineering each have one, and their Klingon and Romulan versions share it. Off by default. |
| Show Connection Icon | Stardate on the Pebble Time 2 only. The bluetooth glyph on the rail, slashed when the phone drops. On by default. |
| Show Quiet Time Icon | Stardate on the Pebble Time 2 only. A muted speaker on the rail during Quiet Time. Off by default. |
| Power Core | What Engineering's rail fills with, such as the phone's battery, a daily goal, or the moon. The battery by default. |
| Left Gauge and Right Gauge | What each gauge on Transporter, Klingon Transporter, and Romulan Transporter fills with. The battery and the step goal by default. |

### Ops Panels

| Setting | What It Does |
| :-- | :-- |
| The Panel Builder | Drag a readout onto a panel, or one panel onto another to swap them. Each layout keeps its own panels, though Romulan Transporter shares Klingon Transporter's and Orbit shares Stardate's. Default puts back the starting panels, Clear empties them, and on Tactical, Engineering, Transporter, and Klingon Transporter the preset buttons fill in a ready-made set. A panel that needs a plugin your phone cannot use says so under the face. |

### Saved Setups

A setup is a whole look: the layout and its mirror, its panels, its gauges or power core, Bar Labels, and the theme.

| Setting | What It Does |
| :-- | :-- |
| Save, Load, and Clear | Save keeps the look above in one of five rows, Load puts a row's look back on the page, and Clear empties the row. A row shows its look and is named from its layout and theme, or from a name you type over it. |
| Night Setup | The setup the watch wears at night. None by default. |
| Quiet Time Setup | The setup the watch wears during Quiet Time, even at night. None by default. |
| Night Comes | At Sunset & Sunrise, the default, from your weather source, or At Custom Times. Shown once a Night Setup is picked. |
| Night Starts and Night Ends | The custom times, 18:00 and 06:00 by default. At Sunset & Sunrise uses them too until the weather brings the sun's times. |

### Animations

| Setting | What It Does |
| :-- | :-- |
| Animations | Turns every animation below on or off at once. They all hold still during Quiet Time. On by default. |
| Red Alert | The screen flashes red when the phone drops. On by default. |
| Panel Blink | A panel's bar blinks when new weather lands, the next event changes, a quote turns up or down, or you meet a goal. On by default. |
| Play On | What plays the bars and charts. Opening the Face by default, or also a Flick of the Wrist or Raise to Look. |
| Raise Delay | How long the watch has to stay raised before they play under Raise to Look: Short, Medium, or Long. Medium by default. |
| How Often | How often they play. Every Time by default. |
| Bars Fill In | Goal bars, progress bars, and the rail gauges sweep out from empty. On by default. |
| Charts Grow | The steps and heart rate charts grow up in a wave. On by default. |
| Transporter Beam | The clock beams in out of a sparkle. On by default. |
| Minute Change | Blinks or scans in the digits that change each minute. Off by default. |
| Rest on Low Battery | Skips every animation at 20% or under while off the charger. On by default. |

### Bluetooth

| Setting | What It Does |
| :-- | :-- |
| Vibrate on Connect | A Short, Long, or Double buzz when the phone reconnects. None by default. |

### Clock

| Setting | What It Does |
| :-- | :-- |
| Date Format | How the banner writes the date. 2026.0618 by default. |
| Time Format | 12-hour, 24-hour, or .beats. Follows the watch by default. |
| Alternate Time Zone | The time on the Alternate Time Zone panel. Search a city, or type UTC or an offset like UTC+05:30. |

### Health

| Setting | What It Does |
| :-- | :-- |
| Steps Readout | Steps, the default, or the distance walked in miles or kilometres. |
| Step, Distance, Calorie, Activity, and Sleep Goals | The daily goals the goal bars measure against. 10,000 steps, 5 km, 2000 kcal, 30 active minutes, and 8 hours by default. |
| Distance Unit | Kilometres or miles, for the Distance Goal Bar. It starts on your Steps Readout's unit. |
| Goal Met Vibration | A buzz the first time each day you reach your step, distance, calorie, or activity goal, except during Quiet Time. Custom plays the Custom Vibration Pattern you type. None by default. |

### Weather

| Setting | What It Does |
| :-- | :-- |
| Temperature Unit | Celsius, the default, or Fahrenheit. |
| Wind Speed Unit | km/h, the default, mph, knots, or m/s. |
| Data Source | Where the weather comes from, as [Weather Sources](#weather-sources) covers. Open-Meteo by default, or the plugin on a new install when one serves the weather. |

### Location Settings

| Setting | What It Does |
| :-- | :-- |
| Enable Phone GPS | The phone looks up where you are for the weather. Off by default. |
| Fallback to Manual Location | Uses the Manual Location when GPS cannot find you. On by default. |
| Manual Location | The city the weather is for when GPS is off or cannot find you. |

**Plugins This Face Supports.** A panel at the foot of the settings page lists the plugins tested with the face and marks the ones on your phone.

## Permissions

The Pebble app asks for these while Plugins / permissions preview is on. None is required, so allow only what you use.

- **Location:** for Enable Phone GPS and for a weather plugin. Without it, a plugin's weather reads NO PERMISSION.
- **Internet for `open-meteo.com`:** for Open-Meteo and the searches on the settings page.
- **Health:** for the heart rate, steps, calorie, sleep, and goal panels.
- **Calendar:** for the Agenda and Next Event panels.
- **Read Music:** for the Now Playing panels. The Pebble app shows it as "See what music is playing".

## Panels

Each panel's bar carries an LCARS word, such as VITALS for the heart rate. Each panel shows its Starfleet look, then its Klingon and Romulan ones. The Pebble Round 2 has no heart rate sensor, so it shows another panel of the same size in place of each heart rate one.

### Readouts

Any of these can go in any panel.

| | | | | | | |
|:--:|:--:|:--:|:--:|:--:|:--:|:--:|
| **Heart Rate**<br>![](resources/thumbnails/heart-slot.png)<br>![](resources/thumbnails/klingon/heart-slot.png)<br>![](resources/thumbnails/romulan/heart-slot.png) | **Steps / Distance**<br>![](resources/thumbnails/steps-slot.png)<br>![](resources/thumbnails/klingon/steps-slot.png)<br>![](resources/thumbnails/romulan/steps-slot.png) | **Battery**<br>![](resources/thumbnails/battery-slot.png)<br>![](resources/thumbnails/klingon/battery-slot.png)<br>![](resources/thumbnails/romulan/battery-slot.png) | **Calories**<br>![](resources/thumbnails/calories-slot.png)<br>![](resources/thumbnails/klingon/calories-slot.png)<br>![](resources/thumbnails/romulan/calories-slot.png) | **Sleep**<br>![](resources/thumbnails/sleep-slot.png)<br>![](resources/thumbnails/klingon/sleep-slot.png)<br>![](resources/thumbnails/romulan/sleep-slot.png) | **Active Minutes**<br>![](resources/thumbnails/active-slot.png)<br>![](resources/thumbnails/klingon/active-slot.png)<br>![](resources/thumbnails/romulan/active-slot.png) | **Moon Phase %**<br>![](resources/thumbnails/moon-pct-slot.png)<br>![](resources/thumbnails/klingon/moon-pct-slot.png)<br>![](resources/thumbnails/romulan/moon-pct-slot.png) |
| **Moon Phase Name**<br>![](resources/thumbnails/moon-phase-slot.png)<br>![](resources/thumbnails/klingon/moon-phase-slot.png)<br>![](resources/thumbnails/romulan/moon-phase-slot.png) | **Next Full / New Moon**<br>![](resources/thumbnails/moon-next-slot.png)<br>![](resources/thumbnails/klingon/moon-next-slot.png)<br>![](resources/thumbnails/romulan/moon-next-slot.png) | **Sunrise**<br>![](resources/thumbnails/sunrise-slot.png)<br>![](resources/thumbnails/klingon/sunrise-slot.png)<br>![](resources/thumbnails/romulan/sunrise-slot.png) | **Sunset**<br>![](resources/thumbnails/sunset-slot.png)<br>![](resources/thumbnails/klingon/sunset-slot.png)<br>![](resources/thumbnails/romulan/sunset-slot.png) | **Length of Day**<br>![](resources/thumbnails/daylight-slot.png)<br>![](resources/thumbnails/klingon/daylight-slot.png)<br>![](resources/thumbnails/romulan/daylight-slot.png) | **Countdown to Sunrise / Sunset**<br>![](resources/thumbnails/sun-next-slot.png)<br>![](resources/thumbnails/klingon/sun-next-slot.png)<br>![](resources/thumbnails/romulan/sun-next-slot.png) | **Humidity**<br>![](resources/thumbnails/humidity-slot.png)<br>![](resources/thumbnails/klingon/humidity-slot.png)<br>![](resources/thumbnails/romulan/humidity-slot.png) |
| **Wind**<br>![](resources/thumbnails/wind-slot.png)<br>![](resources/thumbnails/klingon/wind-slot.png)<br>![](resources/thumbnails/romulan/wind-slot.png) | **UV Index**<br>![](resources/thumbnails/uv-slot.png)<br>![](resources/thumbnails/klingon/uv-slot.png)<br>![](resources/thumbnails/romulan/uv-slot.png) | **High / Low Temperature**<br>![](resources/thumbnails/hilo-slot.png)<br>![](resources/thumbnails/klingon/hilo-slot.png)<br>![](resources/thumbnails/romulan/hilo-slot.png) | **Julian Date**<br>![](resources/thumbnails/julian-slot.png)<br>![](resources/thumbnails/klingon/julian-slot.png)<br>![](resources/thumbnails/romulan/julian-slot.png) | **Day of Year**<br>![](resources/thumbnails/day-of-year-slot.png)<br>![](resources/thumbnails/klingon/day-of-year-slot.png)<br>![](resources/thumbnails/romulan/day-of-year-slot.png) | **Week Number**<br>![](resources/thumbnails/week-slot.png)<br>![](resources/thumbnails/klingon/week-slot.png)<br>![](resources/thumbnails/romulan/week-slot.png) | **Temperature**<br>![](resources/thumbnails/temp-slot.png)<br>![](resources/thumbnails/klingon/temp-slot.png)<br>![](resources/thumbnails/romulan/temp-slot.png) |
| **Conditions**<br>![](resources/thumbnails/conditions-slot.png)<br>![](resources/thumbnails/klingon/conditions-slot.png)<br>![](resources/thumbnails/romulan/conditions-slot.png) | **Epoch Clock**<br>![](resources/thumbnails/epoch-slot.png)<br>![](resources/thumbnails/klingon/epoch-slot.png)<br>![](resources/thumbnails/romulan/epoch-slot.png) | **Swatch Beats**<br>![](resources/thumbnails/beats-slot.png)<br>![](resources/thumbnails/klingon/beats-slot.png)<br>![](resources/thumbnails/romulan/beats-slot.png) | **Alternate Time Zone**<br>![](resources/thumbnails/zone1-slot.png)<br>![](resources/thumbnails/klingon/zone1-slot.png)<br>![](resources/thumbnails/romulan/zone1-slot.png) | **Next Alarm**<br>![](resources/thumbnails/alarm-slot.png)<br>![](resources/thumbnails/klingon/alarm-slot.png)<br>![](resources/thumbnails/romulan/alarm-slot.png) | **Hour Progress**<br>![](resources/thumbnails/hour-progress-slot.png)<br>![](resources/thumbnails/klingon/hour-progress-slot.png)<br>![](resources/thumbnails/romulan/hour-progress-slot.png) | **Day Progress**<br>![](resources/thumbnails/day-progress-slot.png)<br>![](resources/thumbnails/klingon/day-progress-slot.png)<br>![](resources/thumbnails/romulan/day-progress-slot.png) |
| **Week Progress**<br>![](resources/thumbnails/week-progress-slot.png)<br>![](resources/thumbnails/klingon/week-progress-slot.png)<br>![](resources/thumbnails/romulan/week-progress-slot.png) | **Year Progress**<br>![](resources/thumbnails/year-progress-slot.png)<br>![](resources/thumbnails/klingon/year-progress-slot.png)<br>![](resources/thumbnails/romulan/year-progress-slot.png) | **Precipitation**<br>![](resources/thumbnails/precip-slot.png)<br>![](resources/thumbnails/klingon/precip-slot.png)<br>![](resources/thumbnails/romulan/precip-slot.png) | **Feels Like**<br>![](resources/thumbnails/feels-like-slot.png)<br>![](resources/thumbnails/klingon/feels-like-slot.png)<br>![](resources/thumbnails/romulan/feels-like-slot.png) | **Pressure**<br>![](resources/thumbnails/pressure-slot.png)<br>![](resources/thumbnails/klingon/pressure-slot.png)<br>![](resources/thumbnails/romulan/pressure-slot.png) | **Dew Point**<br>![](resources/thumbnails/dew-point-slot.png)<br>![](resources/thumbnails/klingon/dew-point-slot.png)<br>![](resources/thumbnails/romulan/dew-point-slot.png) | **Days Left**<br>![](resources/thumbnails/days-left-slot.png)<br>![](resources/thumbnails/klingon/days-left-slot.png)<br>![](resources/thumbnails/romulan/days-left-slot.png) |
| **Weeks Left**<br>![](resources/thumbnails/weeks-left-slot.png)<br>![](resources/thumbnails/klingon/weeks-left-slot.png)<br>![](resources/thumbnails/romulan/weeks-left-slot.png) | **Weekday Dots**<br>![](resources/thumbnails/weekday-dots-slot.png)<br>![](resources/thumbnails/klingon/weekday-dots-slot.png)<br>![](resources/thumbnails/romulan/weekday-dots-slot.png) | **Phone Battery**<br>![](resources/thumbnails/phone-battery-slot.png)<br>![](resources/thumbnails/klingon/phone-battery-slot.png)<br>![](resources/thumbnails/romulan/phone-battery-slot.png) | **Stock**<br>![](resources/thumbnails/stock-slot.png)<br>![](resources/thumbnails/klingon/stock-slot.png)<br>![](resources/thumbnails/romulan/stock-slot.png) | **Crypto**<br>![](resources/thumbnails/crypto-slot.png)<br>![](resources/thumbnails/klingon/crypto-slot.png)<br>![](resources/thumbnails/romulan/crypto-slot.png) | | |

Alternate Time Zone labels its bar with the city you pick, and reads ZONE 1 until you pick one. The week readouts start the week on Monday. Weekday Dots lights today among the seven days.

### Tall Panels

These fill the top and bottom panels of a column, in either column. Their names end in Block.

| | | | | |
|:--:|:--:|:--:|:--:|:--:|
| **Sensors Block**<br>![](resources/thumbnails/sensors-tall.png)<br>![](resources/thumbnails/klingon/sensors-tall.png)<br>![](resources/thumbnails/romulan/sensors-tall.png) | **Step Goal Block**<br>![](resources/thumbnails/step-goal-block-tall.png)<br>![](resources/thumbnails/klingon/step-goal-block-tall.png)<br>![](resources/thumbnails/romulan/step-goal-block-tall.png) | **Distance Goal Block**<br>![](resources/thumbnails/distance-goal-block-tall.png)<br>![](resources/thumbnails/klingon/distance-goal-block-tall.png)<br>![](resources/thumbnails/romulan/distance-goal-block-tall.png) | **Calorie Goal Block**<br>![](resources/thumbnails/calorie-goal-block-tall.png)<br>![](resources/thumbnails/klingon/calorie-goal-block-tall.png)<br>![](resources/thumbnails/romulan/calorie-goal-block-tall.png) | **Active Minutes Goal Block**<br>![](resources/thumbnails/active-goal-block-tall.png)<br>![](resources/thumbnails/klingon/active-goal-block-tall.png)<br>![](resources/thumbnails/romulan/active-goal-block-tall.png) |
| **Sleep Goal Block**<br>![](resources/thumbnails/sleep-goal-block-tall.png)<br>![](resources/thumbnails/klingon/sleep-goal-block-tall.png)<br>![](resources/thumbnails/romulan/sleep-goal-block-tall.png) | **Heart Rate Block**<br>![](resources/thumbnails/heart-block-tall.png)<br>![](resources/thumbnails/klingon/heart-block-tall.png)<br>![](resources/thumbnails/romulan/heart-block-tall.png) | **Steps by the Hour Block**<br>![](resources/thumbnails/steps-hours-block-tall.png)<br>![](resources/thumbnails/klingon/steps-hours-block-tall.png)<br>![](resources/thumbnails/romulan/steps-hours-block-tall.png) | **Heart Rate by the Hour Block**<br>![](resources/thumbnails/heart-hours-block-tall.png)<br>![](resources/thumbnails/klingon/heart-hours-block-tall.png)<br>![](resources/thumbnails/romulan/heart-hours-block-tall.png) | **Battery Block**<br>![](resources/thumbnails/battery-block-tall.png)<br>![](resources/thumbnails/klingon/battery-block-tall.png)<br>![](resources/thumbnails/romulan/battery-block-tall.png) |
| **Next Alarm Block**<br>![](resources/thumbnails/alarm-block-tall.png)<br>![](resources/thumbnails/klingon/alarm-block-tall.png)<br>![](resources/thumbnails/romulan/alarm-block-tall.png) | **Swatch Beats Block**<br>![](resources/thumbnails/beats-block-tall.png)<br>![](resources/thumbnails/klingon/beats-block-tall.png)<br>![](resources/thumbnails/romulan/beats-block-tall.png) | **Countdown to Sunrise / Sunset Block**<br>![](resources/thumbnails/sun-next-block-tall.png)<br>![](resources/thumbnails/klingon/sun-next-block-tall.png)<br>![](resources/thumbnails/romulan/sun-next-block-tall.png) | **Daylight Block**<br>![](resources/thumbnails/daylight-block-tall.png)<br>![](resources/thumbnails/klingon/daylight-block-tall.png)<br>![](resources/thumbnails/romulan/daylight-block-tall.png) | **Moon Block**<br>![](resources/thumbnails/moon-block-tall.png)<br>![](resources/thumbnails/klingon/moon-block-tall.png)<br>![](resources/thumbnails/romulan/moon-block-tall.png) |
| **UV Index Block**<br>![](resources/thumbnails/uv-block-tall.png)<br>![](resources/thumbnails/klingon/uv-block-tall.png)<br>![](resources/thumbnails/romulan/uv-block-tall.png) | **Hour Progress Block**<br>![](resources/thumbnails/hour-progress-block-tall.png)<br>![](resources/thumbnails/klingon/hour-progress-block-tall.png)<br>![](resources/thumbnails/romulan/hour-progress-block-tall.png) | **Day Progress Block**<br>![](resources/thumbnails/day-progress-block-tall.png)<br>![](resources/thumbnails/klingon/day-progress-block-tall.png)<br>![](resources/thumbnails/romulan/day-progress-block-tall.png) | **Week Progress Block**<br>![](resources/thumbnails/week-progress-block-tall.png)<br>![](resources/thumbnails/klingon/week-progress-block-tall.png)<br>![](resources/thumbnails/romulan/week-progress-block-tall.png) | **Year Progress Block**<br>![](resources/thumbnails/year-progress-block-tall.png)<br>![](resources/thumbnails/klingon/year-progress-block-tall.png)<br>![](resources/thumbnails/romulan/year-progress-block-tall.png) |
| **Next Event Block**<br>![](resources/thumbnails/event-block-tall.png)<br>![](resources/thumbnails/klingon/event-block-tall.png)<br>![](resources/thumbnails/romulan/event-block-tall.png) | **Stock Block**<br>![](resources/thumbnails/stock-block-tall.png)<br>![](resources/thumbnails/klingon/stock-block-tall.png)<br>![](resources/thumbnails/romulan/stock-block-tall.png) | **Crypto Block**<br>![](resources/thumbnails/crypto-block-tall.png)<br>![](resources/thumbnails/klingon/crypto-block-tall.png)<br>![](resources/thumbnails/romulan/crypto-block-tall.png) | | |

The Sensors Block shows the weather glyph, the conditions, and a bigger temperature. The Heart Rate Block's bar shows where the reading sits in today's range, and the Next Alarm Block's fills over the day before it rings.

### Wide Panels

These fill a row, the top or the bottom.

| | | |
|:--:|:--:|:--:|
| **Daylight Bar**<br>![](resources/thumbnails/daylight-bar-wide.png)<br>![](resources/thumbnails/klingon/daylight-bar-wide.png)<br>![](resources/thumbnails/romulan/daylight-bar-wide.png) | **Steps by the Hour**<br>![](resources/thumbnails/steps-hours-wide.png)<br>![](resources/thumbnails/klingon/steps-hours-wide.png)<br>![](resources/thumbnails/romulan/steps-hours-wide.png) | **Heart Rate by the Hour**<br>![](resources/thumbnails/heart-hours-wide.png)<br>![](resources/thumbnails/klingon/heart-hours-wide.png)<br>![](resources/thumbnails/romulan/heart-hours-wide.png) |
| **Now Playing**<br>![](resources/thumbnails/music-wide.png)<br>![](resources/thumbnails/klingon/music-wide.png)<br>![](resources/thumbnails/romulan/music-wide.png) | **Next Event**<br>![](resources/thumbnails/event-wide.png)<br>![](resources/thumbnails/klingon/event-wide.png)<br>![](resources/thumbnails/romulan/event-wide.png) | **Hour Progress Bar**<br>![](resources/thumbnails/hour-progress-bar-wide.png)<br>![](resources/thumbnails/klingon/hour-progress-bar-wide.png)<br>![](resources/thumbnails/romulan/hour-progress-bar-wide.png) |
| **Day Progress Bar**<br>![](resources/thumbnails/day-progress-bar-wide.png)<br>![](resources/thumbnails/klingon/day-progress-bar-wide.png)<br>![](resources/thumbnails/romulan/day-progress-bar-wide.png) | **Week Progress Bar**<br>![](resources/thumbnails/week-progress-bar-wide.png)<br>![](resources/thumbnails/klingon/week-progress-bar-wide.png)<br>![](resources/thumbnails/romulan/week-progress-bar-wide.png) | **Year Progress Bar**<br>![](resources/thumbnails/year-progress-bar-wide.png)<br>![](resources/thumbnails/klingon/year-progress-bar-wide.png)<br>![](resources/thumbnails/romulan/year-progress-bar-wide.png) |
| **UV Index Bar**<br>![](resources/thumbnails/uv-bar-wide.png)<br>![](resources/thumbnails/klingon/uv-bar-wide.png)<br>![](resources/thumbnails/romulan/uv-bar-wide.png) | **Moon Phase and Countdown**<br>![](resources/thumbnails/moon-wide-wide.png)<br>![](resources/thumbnails/klingon/moon-wide-wide.png)<br>![](resources/thumbnails/romulan/moon-wide-wide.png) | **Next Alarm and Countdown**<br>![](resources/thumbnails/alarm-wide-wide.png)<br>![](resources/thumbnails/klingon/alarm-wide-wide.png)<br>![](resources/thumbnails/romulan/alarm-wide-wide.png) |
| **Swatch Beats Bar**<br>![](resources/thumbnails/beats-bar-wide.png)<br>![](resources/thumbnails/klingon/beats-bar-wide.png)<br>![](resources/thumbnails/romulan/beats-bar-wide.png) | **Step Goal Bar**<br>![](resources/thumbnails/step-goal-bar-wide.png)<br>![](resources/thumbnails/klingon/step-goal-bar-wide.png)<br>![](resources/thumbnails/romulan/step-goal-bar-wide.png) | **Distance Goal Bar**<br>![](resources/thumbnails/distance-goal-bar-wide.png)<br>![](resources/thumbnails/klingon/distance-goal-bar-wide.png)<br>![](resources/thumbnails/romulan/distance-goal-bar-wide.png) |
| **Calorie Goal Bar**<br>![](resources/thumbnails/calorie-goal-bar-wide.png)<br>![](resources/thumbnails/klingon/calorie-goal-bar-wide.png)<br>![](resources/thumbnails/romulan/calorie-goal-bar-wide.png) | **Active Minutes Goal Bar**<br>![](resources/thumbnails/active-goal-bar-wide.png)<br>![](resources/thumbnails/klingon/active-goal-bar-wide.png)<br>![](resources/thumbnails/romulan/active-goal-bar-wide.png) | **Sleep Goal Bar**<br>![](resources/thumbnails/sleep-goal-bar-wide.png)<br>![](resources/thumbnails/klingon/sleep-goal-bar-wide.png)<br>![](resources/thumbnails/romulan/sleep-goal-bar-wide.png) |
| **Next Sunrise / Sunset and Countdown**<br>![](resources/thumbnails/sun-next-wide-wide.png)<br>![](resources/thumbnails/klingon/sun-next-wide-wide.png)<br>![](resources/thumbnails/romulan/sun-next-wide-wide.png) | **Compact Clock**<br>![](resources/thumbnails/clock-compact-wide.png) | **Compact Date (STARDATE)**<br>![](resources/thumbnails/stardate-compact-wide.png) |
| **Stock Bar (STOCKS)**<br>![](resources/thumbnails/stock-bar-wide.png)<br>![](resources/thumbnails/klingon/stock-bar-wide.png)<br>![](resources/thumbnails/romulan/stock-bar-wide.png) | **Crypto Bar**<br>![](resources/thumbnails/crypto-bar-wide.png)<br>![](resources/thumbnails/klingon/crypto-bar-wide.png)<br>![](resources/thumbnails/romulan/crypto-bar-wide.png) | |

After dark the Daylight Bar fills towards the next sunrise. Now Playing needs a Pebble app music plugin.

### Full Panels

These fill all four panels of a grid. Clock and Date go on Tactical only, once each, and their compact versions under Wide Panels count as the same clock and date.

| | | |
|:--:|:--:|:--:|
| **Now Playing with Art**<br>![](resources/thumbnails/music-art-full.png)<br>![](resources/thumbnails/klingon/music-art-full.png)<br>![](resources/thumbnails/romulan/music-art-full.png) | **Agenda**<br>![](resources/thumbnails/agenda-full.png)<br>![](resources/thumbnails/klingon/agenda-full.png)<br>![](resources/thumbnails/romulan/agenda-full.png) | **Heart Rate Today**<br>![](resources/thumbnails/heart-today-full.png)<br>![](resources/thumbnails/klingon/heart-today-full.png)<br>![](resources/thumbnails/romulan/heart-today-full.png) |
| **Steps Today**<br>![](resources/thumbnails/steps-today-full.png)<br>![](resources/thumbnails/klingon/steps-today-full.png)<br>![](resources/thumbnails/romulan/steps-today-full.png) | **Hourly Forecast Board**<br>![](resources/thumbnails/forecast-hourly-full.png)<br>![](resources/thumbnails/klingon/forecast-hourly-full.png)<br>![](resources/thumbnails/romulan/forecast-hourly-full.png) | **4-Day Forecast Board**<br>![](resources/thumbnails/forecast-daily-full.png)<br>![](resources/thumbnails/klingon/forecast-daily-full.png)<br>![](resources/thumbnails/romulan/forecast-daily-full.png) |
| **Watchlist**<br>![](resources/thumbnails/watchlist-full.png)<br>![](resources/thumbnails/klingon/watchlist-full.png)<br>![](resources/thumbnails/romulan/watchlist-full.png) | **Crypto Watchlist (CRYPTO)**<br>![](resources/thumbnails/crypto-watchlist-full.png)<br>![](resources/thumbnails/klingon/crypto-watchlist-full.png)<br>![](resources/thumbnails/romulan/crypto-watchlist-full.png) | |
| **Clock**<br>![](resources/thumbnails/clock-full.png) | **Date (STARDATE)**<br>![](resources/thumbnails/stardate-full.png) | |

Heart Rate Today shows the day's high, average, and low beside your heart rate now. Steps Today shows the total, your busiest hour, this hour, and your active minutes. The Agenda shows your next few calendar events.

## Themes

| | | | | |
|:--:|:--:|:--:|:--:|:--:|
| **Classic**<br><img src=".github/images/lcars-stardate/theme_classic.gif" width="75"><br><img src=".github/images/lcars-stardate/theme_classic_gabbro.gif" width="75"> | **Nemesis Blue**<br><img src=".github/images/lcars-stardate/theme_nemesis-blue.gif" width="75"><br><img src=".github/images/lcars-stardate/theme_nemesis-blue_gabbro.gif" width="75"> | **Classic Mono**<br><img src=".github/images/lcars-stardate/theme_mono.gif" width="75"><br><img src=".github/images/lcars-stardate/theme_mono_gabbro.gif" width="75"> | **Voyager**<br><img src=".github/images/lcars-stardate/theme_voyager.gif" width="75"><br><img src=".github/images/lcars-stardate/theme_voyager_gabbro.gif" width="75"> | **Voyager Mono**<br><img src=".github/images/lcars-stardate/theme_voyager-mono.gif" width="75"><br><img src=".github/images/lcars-stardate/theme_voyager-mono_gabbro.gif" width="75"> |
| **Lower Decks**<br><img src=".github/images/lcars-stardate/theme_lower-decks.gif" width="75"><br><img src=".github/images/lcars-stardate/theme_lower-decks_gabbro.gif" width="75"> | **Lower Decks Mono**<br><img src=".github/images/lcars-stardate/theme_lower-decks-mono.gif" width="75"><br><img src=".github/images/lcars-stardate/theme_lower-decks-mono_gabbro.gif" width="75"> | **Lower Decks PADD**<br><img src=".github/images/lcars-stardate/theme_lower-decks-padd.gif" width="75"><br><img src=".github/images/lcars-stardate/theme_lower-decks-padd_gabbro.gif" width="75"> | **Lower Decks PADD Mono**<br><img src=".github/images/lcars-stardate/theme_lower-decks-padd-mono.gif" width="75"><br><img src=".github/images/lcars-stardate/theme_lower-decks-padd-mono_gabbro.gif" width="75"> | **Deep Space Nine**<br><img src=".github/images/lcars-stardate/theme_deep-space-nine.gif" width="75"><br><img src=".github/images/lcars-stardate/theme_deep-space-nine_gabbro.gif" width="75"> |
| **Defiant**<br><img src=".github/images/lcars-stardate/theme_defiant.gif" width="75"><br><img src=".github/images/lcars-stardate/theme_defiant_gabbro.gif" width="75"> | **Borg Replica**<br><img src=".github/images/lcars-stardate/theme_borg-replica.gif" width="75"><br><img src=".github/images/lcars-stardate/theme_borg-replica_gabbro.gif" width="75"> | **Klingon Replica**<br><img src=".github/images/lcars-stardate/theme_klingon-replica.gif" width="75"><br><img src=".github/images/lcars-stardate/theme_klingon-replica_gabbro.gif" width="75"> | **Cardassian Replica**<br><img src=".github/images/lcars-stardate/theme_cardassian-replica.gif" width="75"><br><img src=".github/images/lcars-stardate/theme_cardassian-replica_gabbro.gif" width="75"> | **Romulan Replica**<br><img src=".github/images/lcars-stardate/theme_romulan-replica.gif" width="75"><br><img src=".github/images/lcars-stardate/theme_romulan-replica_gabbro.gif" width="75"> |

## Weather Sources

- **Pebble App: Preferred Source:** the weather plugin you prefer in the Pebble app, such as its own Weather or Weather Enhanced. It needs plugins turned on.
- **Open-Meteo:** free, with no account or key.

For OpenWeatherMap or WeatherAPI.com, install the Weather Enhanced plugin, enter your key in its settings, and pick Pebble App: Preferred Source. The Plugins This Face Supports panel on the settings page links it.

> [!WARNING]
> LCARS Stardate does not need plugins today. If the Pebble app ever makes them the default, the face's own sources may go and the weather would need a plugin.

**From a Plugin.** The weather follows the Pebble app's first weather location and its units, so the face hides its own unit and location settings. The coordinates need a plugin that sends them, such as Weather Enhanced.

**From Open-Meteo.** With Enable Phone GPS on, the weather is for where the phone is, and otherwise for the Manual Location.

**When It Refreshes.** Every 30 minutes, and straight away after you save a weather setting. The watch keeps the last good reading while a fetch fails.

## Stocks and Crypto

The stock and crypto panels read from a stock plugin in the Pebble app, so they need plugins turned on. Your tickers live in the plugin's own settings, and the face keeps no list of its own.

- **Stocks + Crypto** serves both, and can use your own Finnhub, Twelve Data, or Alpha Vantage key. The Plugins This Face Supports panel on the settings page links it.
- **Pebble's Stocks** fills the stock panels only.

Each panel shows the first four of its kind, so put the ones you care about most at the top of the plugin's list. Stocks + Crypto mixes its crypto into the stock list, so a coin among your first four shows on the stock panels too, where one worth under a cent reads 0.00. The crypto panels keep its first digits past the zeros. A triangle points up while a quote rises and down while it falls, and a quote the plugin cannot fetch shows why, such as RATE LIMIT.

## Calendar

The Agenda and Next Event panels read from a calendar plugin in the Pebble app, so they need plugins turned on.

- **Pebble's Calendar** reads the calendars on your phone, the ones switched on in the Pebble app's calendar settings.
- **Calendar Enhanced + iCal** adds up to two iCal links to them. The Plugins This Face Supports panel on the settings page links it.

## Known Limitations

- With the plugin picked and plugins turned off in the Pebble app, the weather reads NO PLUGIN until they are back on.
- With plugins turned off, the calendar panels keep the events they last had, and those drop off as they pass.
- The round layouts have only run in an emulator so far, since my own Pebble Round 2 has not arrived. Please [tell me](#bugs-and-requests) if anything looks off on yours.
- Sunrise, Sunset, Next Alarm, and Alternate Time Zone always read in 24-hour time, since an AM or PM has no room beside the glyph.
- A panel's bar holds nine characters, so Alternate Time Zone shows the first nine letters of a longer city name.

## Credits

- **LCARS Design:** The Starfleet frames are traced from the LCARS Inspired Website Template by [TheLCARS.com](https://www.thelcars.com), with modifications. The Klingon and Romulan frames are my own.
- **Typography:** [Antonio](https://fonts.google.com/specimen/Antonio).
- **Glyphs:** Heart, step, thermometer, UV, spark, fire, snooze, late, calendar, globe, alarm, and volume icons from [UXWing](https://uxwing.com).
- **Weather Icons:** [Erik Flowers](https://github.com/erikflowers/weather-icons), for the weather, the sun, humidity, wind, and the moon phases.
- **Bluetooth Icons:** Bluetooth on and slash icons from [SVG Repo](https://www.svgrepo.com).
- **Weather Data:** [Open-Meteo](https://open-meteo.com), under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).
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
npm run gen:frames                           # packs the frame tables in src/frames into resources/data, from WSL
npm run gen:ring-letters                     # packs the letters the round frames' words are drawn from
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

Never edit a file with `.g.` in its name by hand. Rerun the matching `paf gen lcars-stardate <kind>`, and `paf check` says which one is out of date. The files in `resources/data/` come from `npm run gen:frames` and `npm run gen:ring-letters` instead, and `paf test` fails when one is out of date.

### Project Structure

* **`pebble.appinfo.json`**: the face's identity (uuid, version, message keys, resources).
* **`src/`**: `src/c/` is the watch code, `src/pkjs/` the settings page and the phone side, `src/data/` the starting layout the settings page offers, and `src/frames/` every frame as tables of shapes in C, in a folder for each of Starfleet, Klingon, and Romulan. `src/frames/round/` holds the ones for a round watch, with Orbit's in a folder of their own.
* **`resources/`**: the fonts, icons, Clay thumbnails, and `data/`, the packed frame tables and ring letters.
* **`tools/frame-render/`**: the packer `npm run gen:frames` runs, and a tool that draws every frame on the computer.
* **`tools/ring-letters/`**: the packer `npm run gen:ring-letters` runs, which reads the letters' outlines from the font.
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
