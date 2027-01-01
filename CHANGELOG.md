# Changelog - LCARS Stardate

All notable changes to the LCARS Stardate watchface are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Changed

- Changed Raise Delay to show how long each choice needs the watch held up.

## [3.0.0] - 2026-12-31

### Added

- Added a new settings page in the LCARS style, with Look, Build, Plugins, and Settings tabs. It opens on Look, sends each change to the watch as you make it, and has Undo and Redo.
- Added Plugin panels, which show readings from any plugin on your phone or from your Pebble app complications, at any panel size and in each frame style. Share them with Import Panels and Export All on the Plugins tab.
- Added sharing a saved setup as text, and Export All Settings and Import Settings to back up every setup and setting.
- Added a Clock Mesh switch, which hides the pattern of lines behind the clock on the Klingon and Romulan layouts.
- Added 120 minutes to the Activity Goal choices.
- Added eleven heart rate variability (HRV) panels for the Pebble Time 2, including HRV Trend, Night HRV, HRV by the Hour, HRV Today, and HRV Tuning. HRV tends to rise when you are rested.
- Added HRV Readings, Still Up To, Walking From, and Skip at Start settings, which decide which readings count toward your HRV. *Pebble Time 2 only.*

### Changed

- Changed the Romulan layouts to stand further apart from the Klingon ones. Each panel's tile now sits ahead of its name, the crown has the same coloured tiles as the foot, and Romulan Orbit has brackets round its date and a mark at each quarter hour.
- Changed the words on the frame's blocks back to black in every theme. The darkest blocks in the Mono themes are now lighter, so they stay readable.
- Changed the Starfleet and Romulan Engineering layouts on the Pebble Round 2 to line all of their panels up in one column.
- Changed Use Phone GPS to start on, so the weather follows wherever you are. A choice you already saved is kept.
- Changed Night Comes to Swap Day & Night Setups, starting on Never with Night Starts at 21:00 and Night Ends at 07:00, as on Gridlock. A Night setup you already have keeps swapping on the schedule it had, and one you set up later waits until you pick when to swap.

### Fixed

- Fixed Bar Labels doing nothing on the Klingon and Romulan frames. Right now flips each panel's header there too, with the word at its right end.
- Fixed wide times such as 20:00 running into the frame on Romulan Transporter.
- Fixed LINK and QUIET looking lit while off on Klingon Tactical, and on Klingon Stardate on the Pebble Round 2. The whole block now dims.
- Fixed the longitude showing before the latitude on the mirrored Klingon and Romulan Engineering layouts on the Pebble Round 2.
- Fixed the Steps by the Hour panels no longer updating once the watchface had been running a while.
- Fixed the settings page pointing to a plugins switch the Pebble app no longer has. A Preferred Source with no plugin to serve it now reads Not Offered.
- Fixed the Now Playing panel reading PLUGINS OFF, after a switch the Pebble app no longer has. It now reads NO SOURCE while no music plugin serves it or the Music permission is not allowed.
- Fixed dashes, minus signs, superscripts, and ligatures showing as question marks in calendar events, Now Playing tracks, and the Alternate Time Zone city.

### Notes

- Your setups, panels, and settings carry over to the new settings page, and the watch keeps showing what it showed before the update.
- Each setup now keeps the panels of its own layout only. Panels you arranged on a layout you are not wearing start over on its starter panels when a setup moves to it.

## [2.1.1] - 2026-12-16

### Fixed

- Fixed the daylight bar, gauges, battery, and hourly charts looking empty or too dim in the Mono themes.
- Fixed black text being hard to read on the darkest frame blocks, such as the coordinates in Classic Mono. It is now white there.
- Fixed the bars and hourly charts on the Klingon and Romulan layouts not matching the gauges beside them. Romulan bars are now slanted tiles, and the daylight bar no longer turns pink after sunset.
- Fixed the bars on the Klingon layouts looking full just before a goal was met.
- Fixed today not standing out in Weekday Dots on the Klingon and Romulan layouts. The marks are now triangles on Klingon and slanted tiles on Romulan.
- Fixed the small words in the Klingon theme, which were the same yellow as the readings, and LINK and QUIET, which were too dim while off.
- Fixed the hour block matching its ring in some themes on the Klingon and Romulan Orbit layouts, and gave their LINK and QUIET blocks slanted ends.
- Fixed the gauges on the round Romulan layouts being straight. They now slant as on the Pebble Time 2.
- Fixed Panel Blink barely showing in Classic Mono, and stock and crypto panels blinking for each other's prices.
- Fixed Minute Change flashing orange in the Mono themes, and the Daylight Bar skipping Bars Fill In.

## [2.1.0] - 2026-12-15

### Added

- Added support for the Pebble Round 2, with round versions of all twelve layouts in every theme.
- Added Orbit, a layout just for the Pebble Round 2. The minutes and hours fill two rings around your panels, in Starfleet, Klingon, and Romulan styles.

### Notes

- The Pebble Round 2 has no heart rate sensor, so it shows another panel in place of each heart rate one. Your picks stay saved for a watch that has the sensor.
- I built all of the round layouts in an emulator, since my own batch 1 Pebble Round 2 is still on its way. Still. If yours got there first, please let me know if anything looks off.

## [2.0.0] - 2026-12-11

### Added

- Added Saved Setups, five saved looks with their layout, panels, and theme. One can take over at night and one during Quiet Time.
- Added a choice of when night starts, at sunset or at set times.
- Added a Raise Delay setting for how long Raise to Look waits before the animations play.
- Added stock and crypto panels in every size, read from a stock plugin such as Stocks + Crypto.

### Changed

- Replaced Theme Mode with Saved Setups, which swap the whole look at night or during Quiet Time rather than only the theme.
- Changed the calendar panels to read only from the Pebble app's calendar plugin, so they need plugins turned on. The iCal URL setting is gone.
- Changed the panel builder on the settings page to show the panels in Klingon or Romulan shapes while a Klingon or Romulan layout is picked.
- Dropped the Hourly Vibration and Vibrate on Disconnect settings, since the watch's own Settings now has both, under Sounds & Haptics or Vibrations. Vibrate on Connect stays.
- Dropped OpenWeatherMap and WeatherAPI.com as weather sources. The Weather Enhanced plugin offers both, and the settings page points to it.

### Notes

- If you used a night or Quiet Time theme, it is off after this update. Save a setup with that theme on the settings page and pick it as your Night or Quiet Time setup to bring it back.
- If you used an iCal link, paste it into the Calendar Enhanced + iCal plugin to keep those events on your calendar panels. The Plugins This Face Supports panel on the settings page links it. Until a calendar plugin reaches the face, the calendar panels keep the events they already had, and those drop off as they pass.
- If you used Hourly Vibration or Vibrate on Disconnect, turn on Hourly Notice or On Disconnect in the watch's Settings, under Sounds & Haptics or Vibrations, to keep the buzz.
- If your weather came from OpenWeatherMap or WeatherAPI.com, it comes from Open-Meteo after this update. To keep your source, install the Weather Enhanced plugin, enter your key in its settings, and pick Pebble App: Preferred Source as the Data Source. The key you had saved in the face is cleared.

## [1.22.0] - 2026-12-08

### Added

- Added Klingon and Romulan versions of Tactical.
- Added animations, which you can turn on and off on the settings page.

### Changed

- Redrew every frame with crisp straight edges and smooth curves. Themes and layouts now show the moment you pick them, even with your phone away.
- Filled the empty corner beside Klingon Stardate's date with the grid from Chang's targeting display.
- Shortened the Klingon and Romulan coordinates to two decimals so they fit their readouts.

### Fixed

- Fixed the date on a Starfleet layout keeping a Klingon or Romulan layout's colour after switching from one.

### Notes

- This release clears the theme and layout frames the last version kept on the watch, which frees up to 48 KB of its storage. Nothing needs doing.

## [1.21.0] - 2026-12-04

### Added

- Added my take on Klingon Stardate, with the date over the clock and four panels, and edges drawn after Chang's targeting display.
- Added my take on a Romulan console, with Romulan Stardate, Romulan Engineering, and Romulan Transporter layouts. Each has its own Romulan theme and works with every other theme, and Romulan Stardate and Romulan Engineering can be mirrored.

### Changed

- Changed the Layout setting into a Console picker with a button for each of its layouts, and the Frame Theme setting into tiles showing each theme on your layout. Each layout and theme says whether it comes from the shows or is my own take.
- Moved the panel presets into a Presets tab beside the panel sizes, and tidied the Ops Panels arranger.
- Themes and layouts now download from your phone the first time you pick them and stay on the watch after that, so the watch keeps room for more layouts. If a new pick can't arrive because your phone is away, the face shows Stardate in Classic until it does.

### Fixed

- Fixed the border on the Klingon layouts drawing as a dim double line rather than one clear line.

## [1.20.0] - 2026-11-30

### Added

- Added my take on a Klingon computer terminal, with Klingon Engineering and Klingon Transporter layouts. Each has its own Klingon theme and works with every other theme, and Klingon Engineering can be mirrored.
- Added a Wind Speed Unit setting, so the wind reads in km/h, mph, knots, or m/s. While the weather plugin is the source, the wind follows the plugin's own unit.

### Fixed

- Fixed the Next Event panel's line and the Next Event Block's title sitting a row lower than the panels beside them.

## [1.19.1] - 2026-11-30

### Fixed

- Fixed the Replica themes sitting among the authentic themes in the theme lists. They now come last.

## [1.19.0] - 2026-11-30

### Added

- Added Deep Space Nine and Defiant themes, after the station's and the ship's own displays.
- Added Borg, Klingon, Cardassian, and Romulan Replica themes, each in the colours of that species' screens.

### Fixed

- Fixed the Mono themes looking alike on Transporter. Each now wears its own theme's pattern of greys.

## [1.18.0] - 2026-11-27

### Added

- Added a Transporter layout, with the clock in a frame of its own over eight panels, between two rails that each fill as a gauge of the reading you pick.
- Added a Power Core setting, so Engineering's rail can fill with another reading than the battery, with a word over it saying which.
- Added a Phone Battery readout, for a panel or a rail gauge. It needs plugins turned on in the Pebble app, and reads OFF while they are off.

### Changed

- Changed Mirrored from its own entries in the Layout list to a switch in each layout's settings. A mirrored face stays mirrored.
- Changed the Layout picker to a plain list, since the Frame Theme picker under it already shows each layout.
- Moved Show Connection Icon and Show Quiet Time Icon into Stardate Settings, since only Stardate draws them.

## [1.17.0] - 2026-11-24

### Added

- Added a Layout setting beside Stardate, the default, with a picture of each. Tactical moves the clock into the top frame and four panels between the two elbows, with the date and your coordinates in the bottom frame and two pills showing the phone link and Quiet Time.
- Added the clock and the date as panels on Tactical, full size or a compact row, so either can sit at the top, middle, or bottom, or give way to more panels, for up to twelve. Each layout keeps its own panels.
- Added a mirrored version of each layout, with the rail down the right, and a Bar Labels setting that moves each bar's word to its right end.
- Added an Engineering layout, with the hours over the minutes beside six panels. Its rail is a power core that lights with the battery, with LINK and QUIET blocks for the phone link and Quiet Time.
- Added Activity, Weather, Data, Sleep, and Creator presets beside Default in the panel builder on Tactical and Engineering.

## [1.16.2] - 2026-11-20

### Fixed

- Fixed the settings page showing grey in the Pebble app rather than its black LCARS background.

## [1.16.1] - 2026-11-20

### Fixed

- Fixed the Activity, Sleep, and Goal Alerts headings on the settings page being hard to read, with the coloured bar under each one running through its lettering.
- Fixed the extra space at the foot of the settings page's Health section, under Goal Met Vibration.

## [1.16.0] - 2026-11-20

### Added

- Added wide panels that fill a row: a Daylight Bar showing the sunrise and sunset with how far through the day it is, and Steps by the Hour and Heart Rate by the Hour, each showing the reading now beside a small bar for each hour.
- Added full panels that fill a square of four: Heart Rate Today, charting your heart rate by the hour with the day's high, average, and low, and Steps Today, charting your steps by the hour with the total and your busiest hour.
- Added Now Playing and Next Event across two panels, showing the song playing on your phone, or your next calendar event and when it starts.
- Added Now Playing with Art and an Agenda across four panels, showing the album art with the song and artist, or your next few events. The calendar panels take their events from a Pebble app calendar plugin or a private iCal link you paste under Calendar Preferences.
- Added a note under the panel builder when a panel you placed needs a Pebble app plugin your phone cannot use yet, such as Now Playing while plugins are off.
- Added Hour, Day, Week, and Year Progress as a percent or as a segmented bar, Precipitation, Feels Like, Pressure, Dew Point, Days Left, Weeks Left, and Weekday Dots readouts, and an Hourly and a 4-Day Forecast across four panels.
- Added a UV Index Bar, a Swatch Beats Bar, and bars for the moon and the next alarm, each across two panels. The moon's shows how much is lit and counts down to the next full or new moon, and the alarm's fills over the day before it rings.
- Added the countdown to the next sunrise or sunset across two panels, with the time it comes.
- Added daily goals for steps, distance, calories, active minutes, and sleep, and Goal Bars for each across two panels, showing today's reading and your goal beside a bar of how close you are.
- Added tall panels that fill both panels of a column, each a big reading over a bar or a chart, for the daily goals, your heart rate, the battery, the next alarm, the sun and moon, the next event, and more. They go in either column, so two can sit side by side, and the Sensors Block can now sit on the right too.
- Added a Distance Unit for the Distance Goal Bar, which starts on the unit your Steps Readout shows.
- Added a Goal Met Vibration, which buzzes the first time each day you reach your step, distance, calorie, or activity goal. Pick Short, Long, Double, or a Custom pattern of your own.

### Changed

- Changed the panels to sit evenly between the left rail and the screen's edge.
- Changed the panel builder's list of readouts into tabs by size, named width by height from 1x1 to 2x2, with a row of groups such as Health and Weather under each. A readout already on the face is dimmed in the list.
- Changed the plugin notes on the settings page to say "this face" rather than "this watchface".

### Notes

- This release lists Pebble Health among the watchface's permissions, with the reason "To show your Pebble Health readings". If the Pebble app is set to ask before older apps use permissions, it asks you once after the update to allow health.

## [1.15.1] - 2026-11-14

### Fixed

- Fixed installing or updating the watchface asking for every permission at once, which held the weather until you answered. Each permission now says what it is for, and is asked for when it is first needed.
- Fixed the settings page showing Location Settings above Weather. It now sits straight under Weather, so picking a weather plugin hides it right below.

## [1.15.0] - 2026-11-13

### Added

- Added a Pebble App: Preferred Source choice to the weather Data Source, which shows the weather for the first location in the Pebble app's weather settings. While it is picked, the units and location come from the plugin, and the watchface's own unit and location settings are hidden. The coordinates show only from a weather plugin that serves them.
- Added a list on the settings page of the Pebble app plugins this watchface works with, each with the version that has been tested.

### Changed

- Changed a weather source you have never picked to start on Pebble App: Preferred Source when a plugin on your phone serves it. A source you already picked stays as it is.
- Changed the weather API Key to show only for OpenWeatherMap and WeatherAPI.com, the two sources that need one.
- Changed the weather API Key to keep a key for each source. Switching between OpenWeatherMap and WeatherAPI.com shows that source's own key, and switching back no longer needs the key pasted again.

### Fixed

- Fixed the weather fetching twice each time the watchface starts.
- Fixed the settings page showing extra space under and beside its controls in the Pebble app on Android while plugins are on.

### Notes

- This release needs watch firmware 4.44.3 or later. On older firmware the watch lists LCARS Stardate as incompatible until it updates.
- The Pebble App: Preferred Source choice needs plugins turned on in the Pebble app under Settings, Plugins.
- Pebble app plugins, including my Weather Enhanced, work the same way as the weather sources on this settings page. If the Pebble app makes plugins the default, these sources may be phased out in a later release.
- The first time the watchface starts after this update, your phone sends your settings to the watch once more. Nothing needs doing.

## [1.14.0] - 2026-10-15

### Added

- Added a picture of each frame theme to the Frame Theme picker, so you can see each one before you choose it.
- Added a Theme Mode to settings. Keep one frame theme fixed as before, or pick Day / Night / Quiet to wear it by day and swap to a night theme after dark or a Quiet Time theme while Quiet Time is on.

## [1.13.1] - 2026-10-11

### Fixed

- Fixed Hourly Vibration skipping some hours with the clock set to .beats in a time zone a half hour or 45 minutes off the hour, such as India or Newfoundland.
- Fixed Hourly Vibration staying silent for the repeated hour when the clocks fall back in autumn. A .beats clock in a half hour or 45 minute time zone can still miss that hour.
- Fixed Hourly Vibration buzzing twice when you return to the watchface in the first minute of the hour.
- Fixed the Voyager frame using twice the memory of the other frames. One stray pixel took its artwork past sixteen colours.
- Fixed a reset or reinstalled watch staying on the default settings until you pressed Save. Its weather also stopped refreshing when due.
- Fixed a second clock showing the wrong hour for a while after its city changed its clocks.
- Fixed the settings page describing Fallback to Manual Location wrongly. It only applies when Enable Phone GPS is on but cannot find you.

## [1.13.0] - 2026-09-27

> [!NOTE]
> This release is numbered 1.13.0 as it originally contained a new feature, which was held back before it shipped. Everything that did ship is a fix or a moved setting.

### Changed

- Moved the Alternate Time Zone setting from Location Settings to the Clock section of the settings page. The city you picked is kept.

### Fixed

- Fixed the temperature showing the old number with the new unit, such as 23F for 23°C, after switching units while the phone was offline, when a refresh already under way finished just after, on the first save after installing, or after the Pebble app's data was cleared.
- Fixed your settings sometimes not coming back after an update, leaving the defaults until the Pebble app restarted. Going back to an older version could leave the defaults for good.
- Fixed rain chance and UV showing 0 where the weather service had no reading for them. They show a dash instead.
- Fixed the sun readouts when sunset falls after midnight, as in a northern summer. Daylight read as night, and the countdown to dawn showed hours that were already daylight.
- Fixed the moon countdown jumping to 29 days partway through the night of a new or full moon. The moon now reads as now for that whole night.
- Fixed the Alternate Time Zone list on the settings page opening again after you picked a zone, where a stray tap could change your pick.
- Fixed the UTC offset shown for a zone on the settings page sometimes reading a minute short. Typing an offset such as UTC+5 also showed a name that read as UTC-5.
- Fixed a second finger on the screen moving or dropping the readout you were dragging in the slot builder.
- Fixed the settings page opening on the default for a choice such as the temperature unit, rather than what the watch was set to.
- Fixed a city typed on the settings page and saved without tapping one of the suggestions being lost. The settings page now asks you to pick a place from the list.
- Fixed clearing the alternate time zone on the settings page leaving the old city on the watch. The ZONE 1 readout now shows dashes whenever no zone is picked.
- Fixed the wind reading 0 km/h rather than a dash when OpenWeatherMap had no wind reading.
- Fixed the weather showing clear skies when Open-Meteo, the default weather provider, had no reading for the current conditions.
- Fixed the steps showing -1 just after the watchface opened, or 0 with Health turned off, and the Stats Readout set to distance reading 0.0 all day. It shows dashes until there is a reading.
- Fixed sunrise and sunset, and what follows them, showing hours off when the weather location is in another time zone. Today's high, low, and rain chance could also come from the day before or after.
- Fixed yesterday's high, low, UV, and rain chance staying on the watch as today's when part of the weather refresh kept failing.
- Fixed a weather key that ran out of calls showing API ERROR and using up more calls on retries. It now shows RATE LIMIT until the next refresh.
- Fixed the weather being fetched twice on every refresh, which used up a weather key's calls twice as fast.
- Fixed the weather readouts sometimes staying on dashes for up to half an hour after the watchface started.

### Notes

- This release clears the saved weather once. The weather readouts show dashes until the first refresh after the update, and nothing needs doing to bring them back.

## [1.12.1] - 2026-09-22

### Changed

- A new install now starts with no Alternate Time Zone rather than London, reading UTC until you pick a city.
- The prompt to pick a city again now stands out as a boxed note rather than a loose line of text.

### Fixed

- Fixed the Alternate Time Zone opening empty on the settings page while the watch still showed the old zone. The place name now comes back from the watch.
- Fixed a settings page with no city chosen dropping the Alternate Time Zone to UTC under a bare TZ heading.
- Fixed a city picked for the Alternate Time Zone saving as UTC when the page was saved straight away or with no connection.
- Fixed your settings being replaced by the defaults after installing a new version.

## [1.12.0] - 2026-09-20

### Added

- Added time zones to the Alternate Time Zone picker, so UTC, a zone name such as Europe/London, or an offset like UTC+05:30 can be picked as well as a city.

### Changed

- Changed the Alternate Time Zone sample picture in the drag-and-drop readout list to read ZONE 1 rather than LONDON. The pictures are only there to show a readout's shape, and this one made the slot look like it was fixed to London rather than naming whichever zone you pick.

## [1.11.1] - 2026-09-17

### Changed

- Made the weather arrive sooner on OpenWeatherMap, which is now asked for the reading and the extra readouts together rather than one after the other.

### Fixed

- Fixed a second clock drifting an hour when the clocks changed. Its offset was fixed when you picked the city, so a London picked in winter ran an hour behind all summer. Pick the city again in settings to take up the fix, which the settings page now prompts you to do.
- Fixed the weather sticking on an old reading, or staying blank, until the phone app was restarted. A reading that failed to reach the watch is now sent again, and the watch asking repeatedly while it waits no longer spends a weather lookup each time.
- Fixed drizzle showing the N/A icon on OpenWeatherMap.
- Fixed saving settings always fetching the weather again. Changing a colour or a vibration no longer spends one of your provider's daily lookups.
- Fixed the settings page opening with the wrong values when the watchface had a lot of settings to send back. The watch now sends the whole lot or none of it.

### Notes

- This release clears the saved weather once. The weather readouts show dashes until the next refresh rather than the reading from before the update, and nothing needs doing to bring them back.

## [1.11.0] - 2026-09-07

### Added

- Added a Next Alarm readout for the ops slots. It shows when your next alarm goes off, read straight off the watch, so nothing needs setting up. A slot with no alarm scheduled reads as dashes.

## [1.10.0] - 2026-08-26

### Added

- Added two date formats ending in a Swatch Beats reading, so the date line can show internet time while the clock stays on normal time. The date banner shrinks as needed to fit the longer format.

### Fixed

- Fixed the Classic and Nemesis Blue frames not loading, leaving the watchface on a bare black background. Their artwork exceeded the sixteen-colour limit, causing the frames to use twice the expected memory.

## [1.9.0] - 2026-08-12

### Added

- Added drag-and-drop panel configuration, with a preview of the watchface and available readouts.
- Added a Default button that restores the arrangement the watchface ships with, and a Clear button that empties all four panels.
- Added LCARS-styled settings matching the watchface.
- Added support for splitting the left column into two panels.
- Added moon readouts for illumination, phase, and days until the next full or new moon.
- Added sun readouts for sunrise, sunset, daylight duration, and countdowns to the next sunrise or sunset.
- Added weather readouts for humidity, wind, UV index, and daily high and low.
- Added readouts for battery level, calories, sleep, and active minutes.
- Added calendar readouts for Julian date, day of year, and week number.
- Added an Epoch Clock readout showing the raw Unix time.
- Added a Swatch Beats readout, so you can see internet time without setting the main clock to it.
- Added an Alternate Time Zone readout. Search for a city under Location Settings and the panel shows that city's time under its name.

### Changed

- Panel bars are now drawn by the watchface and take their colour from the theme, reducing the artwork by about a third.
- Sleep, active minutes, and calories are read from the watch again now that they can be displayed.
- Upgrading preserves the existing layout, with panels starting on weather, heart rate, and steps.

### Fixed

- Fixed the partly cloudy icon sitting against the panel bar above it.

## [1.8.0] - 2026-08-03

### Changed

- The watchface no longer tracks or stores health history that it never displays, eliminating unnecessary storage writes.
- The watchface no longer reads sleep, active minutes, or calories from the watch. It has never displayed them, and reading them required an unnecessary storage access once per minute.

### Fixed

- Fixed the watchface making the watch feel slow and unresponsive. It was building and storing a full history of heart rate and step activity that it never displays, and rebuilding it every minute delayed the watch's background work.
- Fixed the heart rate, step, and distance readings going stale while the watch was sitting still. They now refresh once per minute whether or not you have been moving.

## [1.7.0] - 2026-07-29

### Added

- Added a 12-hour time format without a leading zero, so 8:30 rather than 08:30.

## [1.6.1] - 2026-07-28

### Fixed

- Fixed the saved weather reading being lost whenever the watchface reloaded, leaving the watchface blank until the next weather update.
- Fixed failed weather updates not being retried until the weather reading changed.
- Weather now refreshes when the phone reconnects if the previous reading has gone stale.

## [1.6.0] - 2026-07-27

### Added

- Added a Quiet Time indicator beside the Bluetooth icon. A new Show Quiet Time Icon setting under Appearance lets you turn it on or off.
- Added an Hourly Vibration option that vibrates at the top of every hour and stays silent during Quiet Time.
- Added two new frame themes, Voyager and Voyager Mono.

### Changed

- Reorganized settings into Clock, Health, and Weather sections.
- Replaced the Fahrenheit toggle with a Temperature Unit dropdown.

## [1.5.0] - 2026-07-23

> [!IMPORTANT]
> This release corrects the watchface's message keys. As a result, some settings may reset to their defaults after updating and need to be set again.

### Fixed

- Fixed settings changes occasionally not reaching the watch.
- Fixed large settings changes occasionally failing to save.
- Fixed weather sometimes remaining blank after a failed update.
- Fixed weather sometimes remaining blank when using Fallback to Manual Location.

### Changed

- Reworked communication between the phone and watch to improve the reliability of settings, weather, and other updates.

### Notes

- This release changes how weather settings are stored. If weather appears stuck after updating, switch to a different weather provider, save, then switch back to your preferred provider and save again. This refreshes the stored weather configuration.

## [1.4.0] - 2026-07-03

### Added

- Weather now keeps its last reading when a refresh fails or the watchface reloads.
- Weather conditions now use night-specific icons after dark.

### Changed

- Updated watchface backgrounds and settings layout to improve readability.

## [1.3.0] - 2026-06-25

### Added

- Added three fully grayscale Mono theme variations: Classic Mono, Lower Decks Mono, and Lower Decks PADD Mono.

## [1.2.2] - 2026-06-24

### Fixed

- Fixed weather provider errors and rate limits leaving stale weather.
- Fixed location search occasionally saving the wrong city.
- Fixed non-weather settings changes unnecessarily refreshing the weather.

## [1.2.1] - 2026-06-24

### Fixed

- Fixed unrecognised weather conditions showing no icon.
- Fixed switching to or from Swatch Internet Time (.beats) interrupting weather updates.

## [1.2.0] - 2026-06-20

### Added

- Added a Bluetooth connection icon with an optional visibility toggle.
- Added optional Bluetooth connection alerts with configurable vibration patterns.

### Fixed

- Fixed long date formats being clipped in the date banner.

### Fixed

- The longest date formats now shrink to fit within the date banner instead of being clipped. Wide layouts such as the text month and day-of-year formats previously overflowed the banner, and the smaller fallback sizes now sit centered within it.

## [1.1.0] - 2026-06-18

### Added

- Added additional date format options, including day-first, month-first, year-first, text month, and day-of-year formats.

## [1.0.3] - 2026-06-17

### Fixed

- Fixed Swatch Internet Time (.beats) updating only once per minute.

### Changed

- Reduced unnecessary date redraws.

## [1.0.2] - 2026-06-17

### Fixed

- Fixed the Lower Decks PADD battery gauge being difficult to read.

### Changed

- Unified the battery gauge style across all themes.

## [1.0.1] - 2026-06-16

> [!IMPORTANT]
> Due to a build mix-up, the 1.0.0 app store release was not built from the initial commit on main. This changelog tracks changes against the main branch history, so some entries below may not match the exact contents of the published 1.0.0 binary.

### Fixed

- Fixed coordinate readouts occasionally displaying the wrong final digit.
- Fixed saved settings not surviving app updates.
- Fixed the settings screen not reflecting the current watch configuration.
- Fixed unnecessary weather icon reloads.
- Fixed the weather condition text clipping at night.

### Changed

- Rounded traversal distance to the nearest tenth.
- Reduced health stat updates to improve battery life.

## [1.0.0] - 2026-06-14

### Added

- First release of the LCARS Stardate watchface.
