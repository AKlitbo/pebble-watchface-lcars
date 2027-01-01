/**
 * The face's settings, their keys, and their defaults, as one list.
 *
 * Built from the shared template (see paf/ts/pkjs/config-builder.ts). The settings app in src/settings-app
 * draws it: its Settings page draws the ordinary rows as the phone folds them, and its Build, Look, and
 * Setups pages draw the rows the face's model writes itself. Those rows stay here as the build's record of
 * each key, its picks, and its default, which the phone reads for the save and the restore.
 */
import buildConfig from '../../paf/ts/pkjs/config-builder';
import type { ClayConfigItem } from '../../paf/ts/clay/types';
import { allItems, findRow, listHolding } from '../../paf/ts/clay/rows';
import { pluginPanelRows } from '../../paf/ts/readings/plugin-panels';
import { nightScheduleItems } from './night-schedule';
import { hrvRows } from '../../paf/ts/pkjs/hrv-rows';
import { LOOK_DEFAULTS } from '../settings-app/model/defaults';
import type { LookKey } from '../settings-app/model/defaults';
import { GAUGE_OPTIONS } from '../settings-app/build/readouts';
import { WEATHER_HELP } from '../settings-app/rules';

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
    'defaultValue': LOOK_DEFAULTS[messageKey as LookKey],
  };
}

/** A hidden store for one of the keys the settings app's model writes, with the default the watch starts on. */
function store(messageKey: LookKey): ClayConfigItem {
  return { 'type': 'hiddenStore', 'messageKey': messageKey, 'defaultValue': LOOK_DEFAULTS[messageKey] };
}

// the fifteen frame themes. the replicas come last, after the authentic themes and their Mono versions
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

const config = buildConfig({
  // the Day setup's look, which the settings app's model writes from the setup the watch wears by day.
  // the theme row is spelled out here rather than handed to buildConfig's theme shorthand, since that
  // puts it first
  appearanceItems: [
    // kept so the build counts the picks it can hold. each layout saves as twice its number, and the watch
    // reads an odd pick as that layout mirrored. the mirrored picks stay listed, since a watch saved by an
    // older page can still hold one, and the model reads it as the layout with its Mirrored switch on
    {
      'type': 'select',
      'messageKey': 'APPEARANCE_LAYOUT',
      'label': 'Layout',
      'defaultValue': LOOK_DEFAULTS.APPEARANCE_LAYOUT,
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
      // the Look page draws the themes as pictures of the open setup's layout. the row stays a theme picker,
      // since the build counts the watch's themes from its choices
      'type': 'themePreview',
      'messageKey': 'APPEARANCE_THEME',
      'label': 'Frame Theme',
      'defaultValue': LOOK_DEFAULTS.APPEARANCE_THEME,
      'options': THEME_OPTIONS,
    },
    {
      'type': 'select',
      'messageKey': 'APPEARANCE_BAR_LABELS',
      'label': 'Bar Labels',
      'description': 'Which end of each panel\'s bar shows its name, such as ATMOS or STARDATE.',
      'defaultValue': LOOK_DEFAULTS.APPEARANCE_BAR_LABELS,
      'options': [
        { 'label': 'Left (Default)', 'value': 0 },
        { 'label': 'Right', 'value': 1 },
      ],
    },
  ],
  layoutSections: [
    // the rail's settings the watch keeps once for every look, which the Look page draws for the open
    // setup. the two glyph switches join Clock Mesh here once the page is built
    {
      'type': 'section',
      'items': [
        { 'type': 'heading', 'defaultValue': 'Rail' },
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
    },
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
        'defaultValue': LOOK_DEFAULTS.APPEARANCE_ENGINEERING_CORE,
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
        'defaultValue': LOOK_DEFAULTS.APPEARANCE_GAUGE_LEFT,
        'options': GAUGE_OPTIONS,
      },
      {
        'type': 'select',
        'messageKey': 'APPEARANCE_GAUGE_RIGHT',
        'label': 'Right Gauge',
        'description': 'What the right gauge shows.',
        'defaultValue': LOOK_DEFAULTS.APPEARANCE_GAUGE_RIGHT,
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
        // the Day setup's panels in every family's keys. the Stardate layout's four are plain enum settings
        // the watch reads one a key, and Tactical's twelve, Engineering's six, and each Transporter's ride one
        // list apiece the watch reads a cell at a time
        store('APPEARANCE_SLOT_LEFT_BOTTOM'),
        store('APPEARANCE_SLOT_RIGHT_TOP'),
        store('APPEARANCE_SLOT_RIGHT_BOTTOM'),
        store('APPEARANCE_SLOTS_ENGINEERING'),
        store('APPEARANCE_SLOTS_TRANSPORTER'),
        store('APPEARANCE_SLOTS_KLINGON_TRANSPORTER'),
        store('APPEARANCE_SLOTS_TACTICAL'),
        store('APPEARANCE_SLOT_LEFT_TOP'),
        // the Plugin panel stores and the catalogue the plugin editor lists from, which the settings app writes
        ...pluginPanelRows(),
        // where the phone's plugins stand for the Plugin panels lands under this marked line, which the Plugins
        // tab shows, worded as Gridlock's
        {
          'type': 'text',
          'defaultValue': 'Plugin panels show any reading from a plugin on your phone, and the readings you picked in the Pebble app under Settings, Plugins, Complications.',
          'pluginSourceRows': 'readings',
        },
      ],
    },
    {
      'type': 'section',
      'items': [
        { 'type': 'heading', 'defaultValue': 'Saved Setups' },
        // the Night and Quiet Time setups the watch wears, each a setup code or "-" for none, and the
        // library of five the phone keeps for itself. the Setups sheet draws the night schedule's rows
        store('APPEARANCE_NIGHT_SETUP'),
        store('APPEARANCE_QUIET_SETUP'),
        store('APPEARANCE_SETUPS'),
        ...nightScheduleItems(),
        // whether the Build watch stays in view while the page scrolls, "1" for pinned. it starts unpinned,
        // and the phone keeps it for the page alone
        { 'type': 'hiddenStore', 'messageKey': 'LAYOUT_PIN', 'defaultValue': '0' },
      ],
    },
    animationSection(),
  ],
  // the date line runs through readout_date, so it can end in a .beats reading. it opens on the
  // numeric stardate-style date
  date: { beats: true, default: '%Y.%m%d' },
  location: { gpsDefault: true },
  clock: { timeZone: true },
  weather: { description: WEATHER_HELP },
  temperature: {},
  wind: {},
  // the watch's own vibration settings buzz when the phone drops, so Bluetooth offers only Vibrate on
  // Connect. the watch has no buzz for a reconnect
  bluetooth: { disconnectVibe: false, description: 'A Bluetooth icon in the frame, crossed out when the phone disconnects.' },
  quietTime: {},
  steps: {
    label: 'Steps Panel Shows',
    description: 'Whether Steps panels show your step count or the distance you walked.',
  },
  // no panel draws a heart rate bar, so the Heart Rate Limit stays off
  goals: {
    distanceUnit: { description: "The unit on the Distance Goal panels. It starts on your Steps panel's unit." },
    alerts: { custom: true, description: 'Vibrates once a day for each step, distance, calorie, and activity goal you reach.' },
  },
});

// the two glyph toggles only drive the Stardate layout's glyphs. Tactical reads the phone link and
// Quiet Time in its pills, Engineering and Transporter in their rails, and the Klingon and Romulan layouts
// in their own blocks, lamps, and cells, whatever they say, so they hide while any of those is picked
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
 * Moves the Stardate-only toggles into the Rail section, under Clock Mesh, in the order STARDATE_ONLY
 * lists them. The framework builds them in Bluetooth and Appearance, so they are moved here once the
 * page is built, and they keep the rule above that hides them off Stardate.
 *
 * @param items The page's rows, changed in place.
 */
function glyphTogglesToRail(items: ClayConfigItem[]): void {
  const rail = listHolding(items, (item) => item.messageKey === 'APPEARANCE_CLOCK_MESH');

  STARDATE_ONLY.forEach(function (key) {
    const found = findRow(items, (item) => item.messageKey === key);

    if (!found || !rail) {
      return;
    }

    found.list.splice(found.list.indexOf(found.row), 1);
    rail.push(found.row);
  });
}

/**
 * Puts Steps Panel Shows under the Step Goal in Activity, with the units as plain picks, so the distance a Steps
 * panel shows sits beside the goal it counts toward. The framework builds the row above the goals with
 * Distance (Miles) and Distance (Kilometres), so it is moved and its picks renamed once the page is built. The
 * values stay the same, so a saved pick still lands on its unit.
 *
 * @param items The page's rows, changed in place.
 */
function stepsRowToActivity(items: ClayConfigItem[]): void {
  const found = findRow(items, (item) => item.messageKey === 'HEALTH_STEPS_MODE');

  if (!found) {
    return;
  }

  found.row.options = [
    { 'label': 'Steps', 'value': 0 },
    { 'label': 'Miles', 'value': 1 },
    { 'label': 'Kilometres', 'value': 2 },
  ];

  if (!found.list.some((item) => item.messageKey === 'HEALTH_GOAL_STEPS')) {
    return;
  }

  found.list.splice(found.list.indexOf(found.row), 1);
  found.list.splice(found.list.findIndex((item) => item.messageKey === 'HEALTH_GOAL_STEPS') + 1, 0, found.row);
}

/**
 * Sets the Alternate Time Zone's help line in the words the other faces use, naming the panel it fills. The
 * framework builds the row with its own line, so it is set here once the page is built.
 *
 * @param items The page's rows, changed in place.
 */
function timeZoneHelp(items: ClayConfigItem[]): void {
  const found = findRow(items, (item) => item.messageKey === 'CLOCK_TIMEZONE_1');

  if (found) {
    found.row.description = 'Shown on the Alternate Time Zone panel. Search a city or a zone such as Europe/London, or type UTC or an offset such as UTC+05:30.';
  }
}

/**
 * Puts the HRV rows in the Health section, ahead of the Goal Alerts subheading that opens the goal buzz. They
 * stay off the Pebble Round 2, which has no heart rate sensor to take a reading.
 *
 * @param items The page's rows, changed in place.
 */
function hrvRowsToHealth(items: ClayConfigItem[]): void {
  const found = findRow(items, (item) => item.messageKey === 'HEALTH_GOAL_VIBE');

  if (found) {
    found.list.splice(found.list.indexOf(found.row) - 1, 0, ...hrvRows({ capabilities: ['NOT_PLATFORM_GABBRO'], tuning: 'the HRV Tuning panel' }));
  }
}

/** A row with a button under it to one of our plugins' store pages. The settings app draws it, and Clay ignores it. */
type LinkedItem = ClayConfigItem & { link: { label: string; url: string } };

/** Our plugins' store pages, the same listings the other faces link. */
const STORE = {
  weather: 'https://apps.repebble.com/weather-enhanced_f62c8e74dd3c4157abf09a49',
  calendar: 'https://apps.repebble.com/calendar-ical_22c2e12ca01244bfac7e2660',
  stocks: 'https://apps.repebble.com/stocks-crypto_aabbca2fe4f441deb2b5ace7',
};

/**
 * The Calendar and Stocks sections, each with a line naming the panels made for it and a button to our
 * plugin for it, worded as Gridlock's. The page adds where the data comes from, or how to get a plugin,
 * under each marked line.
 */
const PLUGIN_SECTIONS: ClayConfigItem[] = [
  {
    'type': 'section',
    'items': [
      { 'type': 'heading', 'defaultValue': 'Calendar' },
      {
        'type': 'text',
        'defaultValue': 'Next Event and Agenda are panels made for your calendar. They show events from a calendar plugin in the Pebble app. Calendar Enhanced + iCal adds your own iCal feeds.',
        'pluginSourceRows': 'calendar',
        'link': { 'label': 'Get Our Calendar Enhanced + iCal Plugin', 'url': STORE.calendar },
      } as LinkedItem,
    ],
  },
  {
    'type': 'section',
    'items': [
      { 'type': 'heading', 'defaultValue': 'Stocks' },
      {
        'type': 'text',
        'defaultValue': "Stock and Watchlist are panels made for your stocks. They show the first four tickers on a stock plugin's watchlist. Stocks + Crypto adds crypto, market status, and your own API key.",
        'pluginSourceRows': 'stocks',
        'link': { 'label': 'Get Our Stocks + Crypto Plugin', 'url': STORE.stocks },
      } as LinkedItem,
      // the crypto panels read their own kind, so the page puts its notes under this mark. it shows no
      // words of its own, and the page takes it off when there is nothing to say
      { 'type': 'text', 'pluginSourceRows': 'crypto' },
    ],
  },
];

/**
 * Links Weather Enhanced under the Data Source, and puts the Calendar and Stocks sections after
 * Weather Location, so each kind of panel that needs a plugin is set up beside the weather. The settings
 * app's Settings page draws them after Weather.
 *
 * @param items The page, changed in place.
 */
function pluginLinks(items: ClayConfigItem[]): void {
  const source = findRow(items, (item) => item.messageKey === 'WEATHER_PROVIDER');
  const location = items.findIndex((item) => item.type === 'section' && allItems(item.items || []).some((row) => row.messageKey === 'LOCATION_USE_GPS'));

  if (source) {
    (source.row as LinkedItem).link = { 'label': 'Get Our Weather Enhanced Plugin', 'url': STORE.weather };
  }

  items.splice(location >= 0 ? location + 1 : items.length - 1, 0, ...PLUGIN_SECTIONS);
}

hideOffStardate(config);
hrvRowsToHealth(config);
stepsRowToActivity(config);
timeZoneHelp(config);
glyphTogglesToRail(config);
pluginLinks(config);

export default config;
