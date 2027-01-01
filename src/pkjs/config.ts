/**
 * The Clay settings page for this face.
 *
 * Built from the shared template (see paf/ts/pkjs/config-builder.ts), tuned with the layout and
 * LCARS theme pickers and the slot builder for the ops panels.
 */
import buildConfig from '../../paf/ts/pkjs/config-builder';
import type { ClayConfigItem } from '../../paf/ts/clay/types';
import type { ConsoleFamily } from './clay/console-picker-component';
import { allItems, findRow, listHolding } from '../../paf/ts/clay/rows';
import tacticalPresets from '../data/tactical-presets.json';
import { nightScheduleItems } from './night-schedule';
import { hrvRows } from './hrv-rows';
import engineeringPresets from '../data/engineering-presets.json';
import transporterPresets from '../data/transporter-presets.json';
import klingonTransporterPresets from '../data/klingon-transporter-presets.json';
import moduleThumbnails from './clay/module-thumbnails.g';
import moduleThumbnailSets from './clay/module-thumbnail-sets.g';
import moduleMeta from './clay/module-meta';
import themePreviews from './clay/theme-previews-layout-theme.g';
import orbitPreviews from './clay/theme-previews-orbit-theme.g';

// what one panel can show. the value is the C OpsId, so these numbers are the
// contract with src/c/ops/ops.h and are only ever appended to, never reordered
const OPS_OPTIONS = [
  { label: 'Heart Rate (VITALS)', value: 0 },
  { label: 'Steps / Distance (TRAVERSAL)', value: 1 },
  { label: 'Battery (POWER)', value: 2 },
  { label: 'Phone Battery (PHONE)', value: 88 },
  { label: 'Calories (METABOLIC)', value: 3 },
  { label: 'Sleep (REGEN)', value: 4 },
  { label: 'Active Minutes (EXERTION)', value: 5 },
  { label: 'HRV', value: 97 },
  { label: 'HRV Trend', value: 98 },
  { label: 'Night HRV (REGEN HRV)', value: 99 },
  { label: 'Moon Phase % (LUNAR)', value: 6 },
  { label: 'Moon Phase Name (LUNAR)', value: 7 },
  { label: 'Next Full / New Moon', value: 8 },
  { label: 'Sunrise (DAWN)', value: 9 },
  { label: 'Sunset (DUSK)', value: 10 },
  { label: 'Length of Day (DAYLIGHT)', value: 11 },
  { label: 'Countdown to Sunrise / Sunset', value: 12 },
  { label: 'Humidity (ATMOS)', value: 13 },
  { label: 'Wind (AIRFLOW)', value: 14 },
  { label: 'UV Index', value: 15 },
  { label: 'High / Low Temperature (RANGE)', value: 16 },
  { label: 'Julian Date', value: 17 },
  { label: 'Day of Year (SOL)', value: 18 },
  { label: 'Week Number (CYCLE)', value: 19 },
  { label: 'Epoch Clock', value: 24 },
  { label: 'Swatch Beats', value: 25 },
  { label: 'Alternate Time Zone (ZONE 1)', value: 26 },
  { label: 'Next Alarm (ALARM)', value: 27 },
  { label: 'Temperature (THERMAL)', value: 21 },
  { label: 'Conditions (SKY)', value: 22 },
  { label: 'Hour Progress', value: 37 },
  { label: 'Day Progress', value: 38 },
  { label: 'Week Progress', value: 39 },
  { label: 'Year Progress', value: 40 },
  { label: 'Precipitation (PRECIP)', value: 45 },
  { label: 'Feels Like', value: 46 },
  { label: 'Pressure', value: 47 },
  { label: 'Dew Point', value: 48 },
  { label: 'Days Left', value: 49 },
  { label: 'Weeks Left', value: 50 },
  { label: 'Weekday Dots', value: 51 },
  { label: 'Stock', value: 89 },
  { label: 'Crypto', value: 93 },
  { label: 'Empty', value: 20 },
];

// the bigger panels. a block fills two cells of a column, a wide panel fills a row, and a full panel
// fills a 2x2 block. each is only offered where it starts, and the watch reads it as Empty anywhere
// else. a block goes in either column
const BIG_PANELS = [
  { label: 'Sensors Block (weather + temperature)', value: 23 },
  { label: 'Step Goal Block (TRAVERSAL)', value: 64 },
  { label: 'Distance Goal Block (DISTANCE)', value: 65 },
  { label: 'Calorie Goal Block (METABOLIC)', value: 66 },
  { label: 'Active Minutes Goal Block (EXERTION)', value: 67 },
  { label: 'Sleep Goal Block (REGEN)', value: 68 },
  { label: 'Heart Rate Block (VITALS)', value: 69 },
  { label: 'Steps by the Hour Block (TRAVERSAL)', value: 70 },
  { label: 'Heart Rate by the Hour Block (VITALS)', value: 71 },
  { label: 'HRV Block', value: 100 },
  { label: 'HRV by the Hour Block (HRV)', value: 101 },
  { label: 'Heart Rate and HRV Block (VITALS)', value: 102 },
  { label: 'HRV States Block (HRV STATE)', value: 103 },
  { label: 'Battery Block (POWER)', value: 72 },
  { label: 'Next Alarm Block (ALARM)', value: 73 },
  { label: 'Swatch Beats Block', value: 74 },
  { label: 'Countdown to Sunrise / Sunset Block', value: 75 },
  { label: 'Daylight Block (DAYLIGHT)', value: 76 },
  { label: 'Moon Block (LUNAR)', value: 77 },
  { label: 'UV Index Block', value: 78 },
  { label: 'Hour Progress Block', value: 79 },
  { label: 'Day Progress Block', value: 80 },
  { label: 'Week Progress Block', value: 81 },
  { label: 'Year Progress Block', value: 82 },
  { label: 'Next Event Block (SCHEDULE)', value: 83 },
  { label: 'Stock Block', value: 90 },
  { label: 'Crypto Block', value: 94 },
  { label: 'Daylight Bar (DAYLIGHT)', value: 28 },
  { label: 'Steps by the Hour (TRAVERSAL)', value: 29 },
  { label: 'Heart Rate by the Hour (VITALS)', value: 32 },
  { label: 'HRV by the Hour (HRV)', value: 104 },
  { label: 'HRV 2 Hours', value: 105 },
  { label: 'Now Playing (AUDIO)', value: 33 },
  { label: 'Next Event (SCHEDULE)', value: 36 },
  { label: 'Hour Progress Bar', value: 41 },
  { label: 'Day Progress Bar', value: 42 },
  { label: 'Week Progress Bar', value: 43 },
  { label: 'Year Progress Bar', value: 44 },
  { label: 'UV Index Bar', value: 54 },
  { label: 'Moon Phase and Countdown', value: 55 },
  { label: 'Next Alarm and Countdown', value: 56 },
  { label: 'Swatch Beats Bar', value: 57 },
  { label: 'Step Goal Bar (TRAVERSAL GOAL)', value: 58 },
  { label: 'Distance Goal Bar', value: 59 },
  { label: 'Calorie Goal Bar (METABOLIC GOAL)', value: 60 },
  { label: 'Active Minutes Goal Bar (EXERTION GOAL)', value: 61 },
  { label: 'Sleep Goal Bar (REGEN GOAL)', value: 62 },
  { label: 'Next Sunrise / Sunset and Countdown', value: 63 },
  { label: 'Stock Bar (STOCKS)', value: 91 },
  { label: 'Crypto Bar', value: 95 },
  { label: 'Now Playing with Art (AUDIO)', value: 34 },
  { label: 'Agenda (SCHEDULE)', value: 35 },
  { label: 'Hourly Forecast Board', value: 52 },
  { label: '4-Day Forecast Board', value: 53 },
  { label: 'Heart Rate Today (VITALS TODAY)', value: 30 },
  { label: 'HRV Today', value: 106 },
  { label: 'HRV Tuning', value: 107 },
  { label: 'Steps Today (TRAVERSAL TODAY)', value: 31 },
  { label: 'Watchlist', value: 92 },
  { label: 'Crypto Watchlist (CRYPTO)', value: 96 },
  // the clock and the date as panels, which only Tactical places, once each
  { label: 'Clock', value: 84 },
  { label: 'Date (STARDATE)', value: 85 },
  { label: 'Compact Clock', value: 86 },
  { label: 'Compact Date (STARDATE)', value: 87 },
];

// what the builder drags. every readout plus the block with the emoji and tint
// from module-meta riding along
// the builder cannot import that file itself. Clay turns its initialize into text
// and runs it in a webview with no module scope. so the merge happens here and
// rides on the page item
const BUILDER_OPTIONS = [...BIG_PANELS, ...OPS_OPTIONS].map(function (option) {
  const merged: Record<string, unknown> = {};

  Object.assign(merged, option, moduleMeta[option.label]);
  return merged;
});

// what a rail gauge can show. each value is the OpsId of the tall panel the gauge stands for, and
// the watch fills the gauge the way that panel fills its bar. the word in brackets is the one the
// rail shows over it
const GAUGE_OPTIONS = [
  { label: 'Battery (PWR)', value: 72 },
  { label: 'Phone Battery (PHN)', value: 88 },
  { label: 'Step Goal (STEP)', value: 64 },
  { label: 'Distance Goal (DIST)', value: 65 },
  { label: 'Calorie Goal (KCAL)', value: 66 },
  { label: 'Active Minutes Goal (ACT)', value: 67 },
  { label: 'Sleep Goal (SLP)', value: 68 },
  { label: 'Hour Progress (HOUR)', value: 79 },
  { label: 'Day Progress (DAY)', value: 80 },
  { label: 'Week Progress (WEEK)', value: 81 },
  { label: 'Year Progress (YEAR)', value: 82 },
  { label: 'Daylight (SUN)', value: 76 },
  { label: 'Moon (MOON)', value: 77 },
  { label: 'UV Index (UV)', value: 78 },
  { label: 'Swatch Beats (BEAT)', value: 74 },
  { label: 'Next Alarm (ALRM)', value: 73 },
];

/**
 * A section of settings that only one layout has, titled and shown while one of the Layout picks
 * given is picked, and hidden whole otherwise.
 */
function layoutSettings(title: string, picks: number[], items: ClayConfigItem[]): ClayConfigItem {
  const shown = { 'key': 'APPEARANCE_LAYOUT', 'in': picks };
  const heading: ClayConfigItem = { 'type': 'heading', 'defaultValue': title };
  const rows = [heading].concat(items).map(function (item) {
    return Object.assign({}, item, { 'visibleWhen': shown });
  });

  return {
    'type': 'section',
    // the framework hides a marked section's card once every row in it is hidden
    'hideWhenEmpty': true,
    'items': rows,
  };
}

/**
 * The Animations switchboard: one switch for everything, then each animation's own switch, grouped by
 * what plays it. Every row under the main switch hides while it is off, and each keeps its pick for
 * when it comes back on.
 */
function animationSection(): ClayConfigItem {
  const shown = { 'key': 'ANIMATION_ON', 'in': [true] };
  const rows: ClayConfigItem[] = [
    { 'type': 'heading', 'defaultValue': 'When Something Happens', 'size': 5 },
    {
      'type': 'toggle',
      'messageKey': 'ANIMATION_RED_ALERT',
      'label': 'Red Alert',
      'description': 'The whole screen flashes red when your phone disconnects.',
      'defaultValue': true,
    },
    {
      'type': 'toggle',
      'messageKey': 'ANIMATION_PANEL_BLINK',
      'label': 'Panel Blink',
      'description': "A panel's bar blinks when new weather arrives, your next event changes, a quote turns up or down, or you meet a goal.",
      'defaultValue': true,
    },
    { 'type': 'heading', 'defaultValue': 'When You Look', 'size': 5 },
    {
      'type': 'select',
      'messageKey': 'ANIMATION_TRIGGER',
      'label': 'Play On',
      'description': 'What starts the animations below. Opening the face also counts when a notification closes. Raise to Look watches your wrist, which uses a little more battery, and it rests while an HRV reading is being taken.',
      'defaultValue': 0,
      'options': [
        { 'label': 'Opening the Face (Default)', 'value': 0 },
        { 'label': 'Opening or a Flick of the Wrist', 'value': 1 },
        { 'label': 'Opening or Raise to Look', 'value': 2 },
      ],
    },
    {
      'type': 'select',
      'messageKey': 'ANIMATION_RAISE_DELAY',
      'visibleWhen': { 'key': 'ANIMATION_TRIGGER', 'in': [2] },
      'label': 'Raise Delay',
      'description': 'How long the watch has to stay raised before the animations play. Short starts sooner. Long ignores more arm swings.',
      'defaultValue': 1,
      'options': [
        { 'label': 'Short', 'value': 0 },
        { 'label': 'Medium (Default)', 'value': 1 },
        { 'label': 'Long', 'value': 2 },
      ],
    },
    {
      'type': 'select',
      'messageKey': 'ANIMATION_OFTEN',
      'label': 'How Often',
      'description': 'Limits how often they play. A longer gap saves battery.',
      'defaultValue': 0,
      'options': [
        { 'label': 'Every Time (Default)', 'value': 0 },
        { 'label': 'At Most Every 15 Minutes', 'value': 1 },
        { 'label': 'At Most Once an Hour', 'value': 2 },
      ],
    },
    {
      'type': 'toggle',
      'messageKey': 'ANIMATION_BARS',
      'label': 'Bars Fill In',
      'description': 'Goal bars, progress bars, and gauges fill in from empty.',
      'defaultValue': true,
    },
    {
      'type': 'toggle',
      'messageKey': 'ANIMATION_CHARTS',
      'label': 'Charts Grow',
      'description': 'The charts of your day rise in a wave.',
      'defaultValue': true,
    },
    {
      'type': 'toggle',
      'messageKey': 'ANIMATION_BEAM',
      'label': 'Transporter Beam',
      'description': 'The clock sparkles into place, like a transporter beam.',
      'defaultValue': true,
    },
    { 'type': 'heading', 'defaultValue': 'On the Clock', 'size': 5 },
    {
      'type': 'select',
      'messageKey': 'ANIMATION_MINUTE',
      'label': 'Minute Change',
      'description': 'Animates the digits that change each minute. Blink flashes them in the theme\'s accent. Scan wipes them in from the top. Either one uses a little more battery.',
      'defaultValue': 0,
      'options': [
        { 'label': 'Off (Default)', 'value': 0 },
        { 'label': 'Blink', 'value': 1 },
        { 'label': 'Scan', 'value': 2 },
      ],
    },
    { 'type': 'heading', 'defaultValue': 'Battery', 'size': 5 },
    {
      'type': 'toggle',
      'messageKey': 'ANIMATION_LOW_BATTERY',
      'label': 'Rest on Low Battery',
      'description': 'Pauses every animation at 20% battery or less, unless the watch is charging.',
      'defaultValue': true,
    },
  ];

  const head: ClayConfigItem[] = [
    { 'type': 'heading', 'defaultValue': 'Animations' },
    {
      'type': 'toggle',
      'messageKey': 'ANIMATION_ON',
      'label': 'Animations',
      'description': 'Turns every animation off at once. Your choices below are kept for when you turn them back on. They all hold still during Quiet Time.',
      'defaultValue': true,
    },
  ];

  return {
    'type': 'section',
    'items': head.concat(rows.map(function (item) {
      // a row with its own condition keeps it, and the main switch has to be on as well
      const own = item.visibleWhen;

      return Object.assign({}, item, { 'visibleWhen': own ? [shown, ...(Array.isArray(own) ? own : [own])] : shown });
    })),
  };
}

/** A layout's Mirrored switch, which runs its rail down the right while its panels keep their places. */
function mirrorRow(messageKey: string): ClayConfigItem {
  return {
    'type': 'toggle',
    'messageKey': messageKey,
    'label': 'Mirrored',
    'description': 'Puts the rail on the right. Your panels stay where they are.',
    'defaultValue': false,
  };
}

// the fifteen frame themes, shared by the Frame Theme picker and the night and Quiet Time pickers
// the replicas come last, after the authentic themes and their Mono versions
const THEME_OPTIONS = [
  { label: 'Classic', value: 0 },
  { label: 'Nemesis Blue', value: 3 },
  { label: 'Deep Space Nine', value: 9 },
  { label: 'Defiant', value: 10 },
  { label: 'Classic Mono', value: 4 },
  { label: 'Voyager', value: 7 },
  { label: 'Voyager Mono', value: 8 },
  { label: 'Lower Decks', value: 1 },
  { label: 'Lower Decks Mono', value: 5 },
  { label: 'Lower Decks PADD', value: 2 },
  { label: 'Lower Decks PADD Mono', value: 6 },
  { label: 'Borg Replica', value: 11 },
  { label: 'Klingon Replica', value: 12 },
  { label: 'Cardassian Replica', value: 13 },
  { label: 'Romulan Replica', value: 14 },
];

// the consoles the Layout picker offers, each with its layouts by pick, in the order the buttons show.
// a name two consoles share, such as Engineering, is kept when switching between them
// each layout's hint is the line shown under the buttons while it is picked
const CONSOLES: ConsoleFamily[] = [
  {
    label: 'Starfleet',
    colour: '#ff9c00',
    layouts: [
      { label: 'Stardate', value: 0, hint: 'The classic LCARS look, with a big clock and the stardate over four panels.' },
      { label: 'Tactical', value: 2, hint: 'Up to twelve panels in three frames. The clock and date are panels too, so you can move them or swap them out.' },
      { label: 'Engineering', value: 4, hint: 'The hours over the minutes beside six panels, with a power core gauge down the rail.' },
      { label: 'Transporter', value: 6, hint: 'The clock in its own frame over eight panels, with a gauge down each side.' },
      { label: 'Orbit', value: 24, round: true, hint: 'The minutes and hours fill two rings around four panels, and a block carries each number.' },
    ],
  },
  {
    label: 'Klingon',
    colour: '#e8452c',
    layouts: [
      { label: 'Stardate', value: 12, hint: 'Sharp angles and a hexagon mesh, with the date over the clock and four panels below.' },
      { label: 'Tactical', value: 20, hint: "Up to twelve panels in three bays, with Chang's lamps and your coordinates beside them." },
      { label: 'Engineering', value: 10, hint: 'The hours over the minutes in a tall hexagon, beside six panels.' },
      { label: 'Transporter', value: 8, hint: 'The clock in a hexagon over six panels, with a slat gauge down each side.' },
      { label: 'Orbit', value: 26, round: true, hint: 'The minutes and hours fill two straight sided rings around four panels, and a block carries each number.' },
    ],
  },
  {
    label: 'Romulan',
    colour: '#2fc4a2',
    layouts: [
      { label: 'Stardate', value: 18, hint: 'Thin double lines and stepped corners, with the date over the clock and four panels below.' },
      { label: 'Tactical', value: 22, hint: 'Up to twelve panels in three bays, between thin double lines, with your coordinates beside them.' },
      { label: 'Engineering', value: 16, hint: 'The hours over the minutes, beside six panels.' },
      { label: 'Transporter', value: 14, hint: 'The clock over six panels, with a gauge down each side.' },
      { label: 'Orbit', value: 28, round: true, hint: 'The minutes and hours fill two rings around four panels, in a notched border, and a block carries each number.' },
    ],
  },
];

const config = buildConfig({
  heading: 'Watchface Configuration',
  // the framework's default intro leaves weather out, and this face has it
  intro: 'Personalize your layout, dial in your weather preferences, and make this watchface your own.',
  // the Layout picker leads, then the frame theme with a shot of each. the theme picker is spelled
  // out here rather than handed to buildConfig's theme shorthand, since that puts it first
  appearanceItems: [
    // a console dropdown and a button for each of its layouts, so neither list grows long as consoles
    // are added. it saves nothing itself. it hides the Layout dropdown under it and drives that
    Object.assign({
      'type': 'consolePicker',
      'label': 'Console',
      'controls': 'APPEARANCE_LAYOUT',
    }, { 'families': CONSOLES }),
    // the plain dropdown the console picker drives, kept so the build counts the picks it can hold.
    // each layout saves as twice its number, and the watch reads an odd pick as that layout mirrored.
    // the mirrored picks stay listed so Clay can fill in one a watch already has saved, and
    // slot-layout-fn turns it into the layout's own Mirrored switch and then takes them off the list
    {
      'type': 'select',
      'messageKey': 'APPEARANCE_LAYOUT',
      'label': 'Layout',
      'defaultValue': 0,
      'options': [
        { 'label': 'Stardate (Default)', 'value': 0 },
        { 'label': 'Stardate Mirrored', 'value': 1 },
        { 'label': 'Tactical', 'value': 2 },
        { 'label': 'Tactical Mirrored', 'value': 3 },
        { 'label': 'Engineering', 'value': 4 },
        { 'label': 'Engineering Mirrored', 'value': 5 },
        { 'label': 'Transporter', 'value': 6 },
        { 'label': 'Klingon Stardate', 'value': 12 },
        { 'label': 'Klingon Stardate Mirrored', 'value': 13 },
        { 'label': 'Klingon Engineering', 'value': 10 },
        { 'label': 'Klingon Engineering Mirrored', 'value': 11 },
        { 'label': 'Klingon Transporter', 'value': 8 },
        { 'label': 'Romulan Stardate', 'value': 18 },
        { 'label': 'Romulan Stardate Mirrored', 'value': 19 },
        { 'label': 'Romulan Engineering', 'value': 16 },
        { 'label': 'Romulan Engineering Mirrored', 'value': 17 },
        { 'label': 'Romulan Transporter', 'value': 14 },
        { 'label': 'Klingon Tactical', 'value': 20 },
        { 'label': 'Klingon Tactical Mirrored', 'value': 21 },
        { 'label': 'Romulan Tactical', 'value': 22 },
        { 'label': 'Romulan Tactical Mirrored', 'value': 23 },
        { 'label': 'Orbit', 'value': 24 },
        { 'label': 'Klingon Orbit', 'value': 26 },
        { 'label': 'Romulan Orbit', 'value': 28 },
      ],
    },
    {
      // the face's own themePreview, drawn as a grid of shots, stands in for the framework's
      'type': 'themePreview',
      'messageKey': 'APPEARANCE_THEME',
      'label': 'Frame Theme',
      'defaultValue': 0,
      'options': THEME_OPTIONS,
      // each layout has its own shot of every theme, so the picture follows the Layout picked above
      // Orbit is only on a round watch, so its shots sit in a map of their own, with a blank for any other
      'previews': Object.assign({}, themePreviews, orbitPreviews),
      'previewsByKey': 'APPEARANCE_LAYOUT',
    },
    {
      'type': 'select',
      'messageKey': 'APPEARANCE_BAR_LABELS',
      'label': 'Bar Labels',
      'description': 'Which end of each panel\'s bar shows its name, such as ATMOS or STARDATE.',
      'defaultValue': 0,
      'options': [
        { 'label': 'Left (Default)', 'value': 0 },
        { 'label': 'Right', 'value': 1 },
      ],
    },
    {
      'type': 'toggle',
      'messageKey': 'APPEARANCE_CLOCK_MESH',
      'label': 'Clock Mesh',
      'description': 'Shows the pattern of lines behind the clock on the Klingon and Romulan layouts.',
      'defaultValue': true,
      // Tactical and Orbit have no mesh behind their clocks
      'visibleWhen': { 'key': 'APPEARANCE_LAYOUT', 'in': [8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19] },
    },
  ],
  layoutSections: [
    // Klingon Stardate and Romulan Stardate share the Stardate layout's settings, its Mirrored switch
    // among them
    layoutSettings('Stardate Settings', [0, 1, 12, 13, 18, 19], [mirrorRow('APPEARANCE_MIRROR_STARDATE')]),
    // Klingon Tactical and Romulan Tactical share Tactical's settings, its Mirrored switch among them
    layoutSettings('Tactical Settings', [2, 3, 20, 21, 22, 23], [mirrorRow('APPEARANCE_MIRROR_TACTICAL')]),
    // Klingon Engineering and Romulan Engineering share Engineering's settings, its Mirrored switch and
    // power core among them
    layoutSettings('Engineering Settings', [4, 5, 10, 11, 16, 17], [
      mirrorRow('APPEARANCE_MIRROR_ENGINEERING'),
      {
        'type': 'select',
        'messageKey': 'APPEARANCE_ENGINEERING_CORE',
        'label': 'Power Core',
        'description': 'What the power core down the rail shows. The word above its reading tells you which.',
        'defaultValue': 72,
        'options': GAUGE_OPTIONS,
      },
    ]),
    // the Klingon and Romulan Transporters' slat gauges read the same two picks as Transporter's rails
    layoutSettings('Transporter Settings', [6, 7, 8, 9, 14, 15], [
      {
        'type': 'select',
        'messageKey': 'APPEARANCE_GAUGE_LEFT',
        'label': 'Left Gauge',
        'description': 'What the left gauge shows. The word at its top tells you which.',
        'defaultValue': 72,
        'options': GAUGE_OPTIONS,
      },
      {
        'type': 'select',
        'messageKey': 'APPEARANCE_GAUGE_RIGHT',
        'label': 'Right Gauge',
        'description': 'What the right gauge shows.',
        'defaultValue': 64,
        'options': GAUGE_OPTIONS,
      },
    ]),
    {
      'type': 'section',
      'items': [
        {
          'type': 'heading',
          'defaultValue': 'Ops Panels',
        },
        {
          'type': 'text',
          'defaultValue': 'Drag readouts onto the layout picked above. Each layout keeps its own panels. Sun and weather readouts need a weather source, set up below. Stock and crypto readouts need a plugin, and Stocks + Crypto serves both.',
        },
        // the panels the builder does not own outright. a Clay component carries one message key,
        // so the Stardate layout's other three ride hidden stores it writes to by class, and the watch
        // reads all four as plain enum settings. Tactical's twelve, Engineering's six, and Transporter's
        // eight each ride one more store as a list the watch reads a cell at a time. the stores sit above the builder, since Clay has not built a
        // row below it yet when the builder reads them
        {
          'type': 'hiddenStore',
          'messageKey': 'APPEARANCE_SLOT_LEFT_BOTTOM',
          'storeClass': 'sb-lb',
          'defaultValue': '20',
        },
        {
          'type': 'hiddenStore',
          'messageKey': 'APPEARANCE_SLOT_RIGHT_TOP',
          'storeClass': 'sb-rt',
          'defaultValue': '0',
        },
        {
          'type': 'hiddenStore',
          'messageKey': 'APPEARANCE_SLOT_RIGHT_BOTTOM',
          'storeClass': 'sb-rb',
          'defaultValue': '1',
        },
        {
          'type': 'hiddenStore',
          'messageKey': 'APPEARANCE_SLOTS_ENGINEERING',
          'storeClass': 'sb-eng',
          'defaultValue': engineeringPresets.default.join(','),
        },
        {
          'type': 'hiddenStore',
          'messageKey': 'APPEARANCE_SLOTS_TRANSPORTER',
          'storeClass': 'sb-trn',
          'defaultValue': transporterPresets.default.join(','),
        },
        {
          'type': 'hiddenStore',
          'messageKey': 'APPEARANCE_SLOTS_KLINGON_TRANSPORTER',
          'storeClass': 'sb-ktr',
          'defaultValue': klingonTransporterPresets.default.join(','),
        },
        {
          'type': 'hiddenStore',
          'messageKey': 'APPEARANCE_SLOTS_TACTICAL',
          'storeClass': 'sb-tac',
          'defaultValue': tacticalPresets.default.join(','),
        },
        {
          'type': 'slotBuilder',
          'messageKey': 'APPEARANCE_SLOT_LEFT_TOP',
          'defaultValue': '23',
          'moduleOptions': BUILDER_OPTIONS,
          'moduleThumbnails': moduleThumbnails,
          'moduleThumbnailSets': moduleThumbnailSets,
        },
      ],
    },
    {
      'type': 'section',
      'items': [
        { 'type': 'heading', 'defaultValue': 'Saved Setups' },
        // the stores go above the component, since it looks them up as the page is handed over. each
        // carries a code the watch wears, or "0" for none
        {
          'type': 'hiddenStore',
          'messageKey': 'APPEARANCE_NIGHT_SETUP',
          'storeClass': 'lc-night',
          'defaultValue': '0',
        },
        {
          'type': 'hiddenStore',
          'messageKey': 'APPEARANCE_QUIET_SETUP',
          'storeClass': 'lc-quiet',
          'defaultValue': '0',
        },
        {
          'type': 'setupLibrary',
          'messageKey': 'APPEARANCE_SETUPS',
          'defaultValue': '',
        },
        ...nightScheduleItems(),
      ],
    },
    animationSection(),
  ],
  // the date line runs through readout_date, so it can end in a .beats reading. it opens on the
  // numeric stardate-style date
  date: { beats: true, default: '%Y.%m%d' },
  location: { gpsDefault: false, placeholder: 'Search a city, e.g. Phoenix' },
  clock: { timeZone: true, timeZonePlaceholder: 'e.g. Phoenix, UTC, or Europe/London' },
  weather: {},
  temperature: {},
  wind: {},
  // the watch's own vibration settings buzz when the phone drops, so Bluetooth offers only Vibrate on
  // Connect. the watch has no buzz for a reconnect
  bluetooth: { disconnectVibe: false },
  quietTime: {},
  steps: {
    label: 'Steps Readout',
    description: 'Whether Steps panels show your step count or the distance you walked.',
  },
  // no panel draws a heart rate bar, so the Heart Rate Limit stays off
  goals: {
    distanceUnit: { description: 'The unit the Distance Goal Bar uses. It starts on your Steps Readout unit.' },
    alerts: { custom: true },
  },
});

// the two glyph toggles only drive the Stardate layout's glyphs. Tactical reads the phone link and
// Quiet Time in its pills, Engineering and Transporter in their rails, and the Klingon and Romulan layouts
// in their own blocks, lamps, and cells, whatever they say, so they hide while any of those is picked. Klingon Stardate
// shows Stardate Settings, so they stay in that section and hide there on their own
const STARDATE_ONLY = ['CONNECTION_BLUETOOTH_ICON', 'APPEARANCE_QUIET_TIME_ICON'];

/**
 * Hides the Stardate-only toggles while any other layout is picked. The framework builds those rows, so the
 * rule is added to them here once the page is built.
 *
 * @param items The page's rows, searched down through every section.
 */
function hideOffStardate(items: ClayConfigItem[]): void {
  allItems(items).forEach(function (item) {
    if (item.messageKey && STARDATE_ONLY.indexOf(item.messageKey) >= 0) {
      item.visibleWhen = { 'key': 'APPEARANCE_LAYOUT', 'in': [0, 1] };
    }
  });
}

/**
 * Moves the Stardate-only toggles into Stardate Settings, under Mirrored, in the order STARDATE_ONLY
 * lists them. The framework builds them in Bluetooth and Appearance, so they are moved here once the
 * page is built, and they keep the rule above that hides them off Stardate.
 *
 * @param items The page's rows, changed in place.
 */
function glyphTogglesToStardate(items: ClayConfigItem[]): void {
  const stardate = listHolding(items, (item) => item.messageKey === 'APPEARANCE_MIRROR_STARDATE');

  STARDATE_ONLY.forEach(function (key) {
    const found = findRow(items, (item) => item.messageKey === key);

    if (!found || !stardate) {
      return;
    }

    found.list.splice(found.list.indexOf(found.row), 1);
    stardate.push(found.row);
  });
}

// the face offers Open-Meteo and the plugin, so the line above the weather's Data Source says where
// the other two providers went. the framework drops this line with the select on a page that has none
const WEATHER_LEAD = 'Choose where your watch pulls its weather data. Open-Meteo works right out of the box with no setup required. '
  + 'For OpenWeatherMap or WeatherAPI.com, install the Weather Enhanced plugin, which Plugins This Face Supports links, '
  + 'and pick Pebble App: Preferred Source.';

/**
 * Points the weather's lead line at Weather Enhanced for the providers this face leaves out.
 *
 * @param items The page's rows, searched down through every section.
 */
function weatherLeadToPlugin(items: ClayConfigItem[]): void {
  allItems(items).forEach(function (item) {
    if (item.pluginSourceLead === 'WEATHER_PROVIDER') {
      item.defaultValue = WEATHER_LEAD;
    }
  });
}

/**
 * Puts the HRV rows in the Health section, ahead of the Goal Alerts subheading that opens the goal buzz.
 *
 * @param items The page's rows, changed in place.
 */
function hrvRowsToHealth(items: ClayConfigItem[]): void {
  const found = findRow(items, (item) => item.messageKey === 'HEALTH_GOAL_VIBE');

  if (found) {
    found.list.splice(found.list.indexOf(found.row) - 1, 0, ...hrvRows());
  }
}

hideOffStardate(config);
hrvRowsToHealth(config);
glyphTogglesToStardate(config);
weatherLeadToPlugin(config);

export default config;
