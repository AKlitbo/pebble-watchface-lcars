// generated from src/pkjs/clay/builder/setups.manifest.ts by the Clay generator
// do not edit by hand: run `paf gen <face> clay` after changing the sources
/**
 * Clay custom component for the saved setups.
 *
 * Five rows, each a whole look saved from the settings page: the layout and
 * its mirror, the theme, Bar Labels, the gauges and core, and the panels. Save
 * Current keeps the look in a row and Load puts it back. One row can be the
 * Night setup and one the Quiet Time setup.
 *
 * The value it round trips is the library as JSON, this component's own
 * message key. The watch never reads it. The Night and Quiet Time setups go
 * to the watch on two hidden stores of their own.
 *
 * IMPORTANT: initialize and the manipulator run inside the Clay config webview,
 * a separate JS context. They must be self contained, which is why the generator
 * inlines every piece below into one initialize. The page itself reaches it
 * through the _suPage hook, which the face's customClay calls once it is built.
 */
module.exports = {
  name: "setupLibrary",

  template: "<div class=\"component su\">  <p class=\"su-desc\">Save keeps the look above in a row. Load puts a saved look back on the page. Pick one for night and one for Quiet Time, and the watch swaps to it on its own.</p>  <div class=\"su-rows\"></div>  <div class=\"component component-select su-role\">    <label class=\"tap-highlight\">      <span class=\"label\">Night Setup</span>      <span class=\"value su-night-value\"></span>      <select class=\"su-night\"></select>    </label>  </div>  <div class=\"component component-select su-role\">    <label class=\"tap-highlight\">      <span class=\"label\">Quiet Time Setup</span>      <span class=\"value su-quiet-value\"></span>      <select class=\"su-quiet\"></select>    </label>  </div>  <input type=\"hidden\" class=\"su-value\"></div>",

  style: ".su-desc{margin:0 0 10px;font-size:13px;line-height:1.4;opacity:0.75}.su-rows{display:flex;flex-direction:column;gap:8px;margin-bottom:12px}.su-row{display:flex;align-items:center;gap:10px}.su-pic{flex:0 0 auto;width:50px;height:57px;border-radius:6px;background:#16161c center / cover no-repeat}.su-round .su-pic{width:57px;border-radius:50%}.su-main{flex:1 1 auto;min-width:0}.su-name{width:100%;box-sizing:border-box;margin:0 0 5px;padding:3px 6px;border:1px solid #3a3a44;border-radius:4px;background:transparent;color:inherit;font-family:'LcarsAntonio','Arial Narrow',sans-serif;font-size:15px;letter-spacing:0.03em}.su-empty .su-name{border-color:transparent;opacity:0.5}.su-btns{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:5px}.su-btns .sb-btn{color:#ccaaff}.su-btns .sb-btn:active{background:#aa55ff;color:#000}.su-btns .sb-btn[disabled]{opacity:0.35}.su-role.component{padding:0;margin:0 -12px}",

  manipulator: {
    set: function (value) {
      this.$element[0]._suSet(value || '');
    },
    get: function () {
      return this.$element[0]._suGet();
    }
  },

  initialize: function () {
    var __clayComponent = (() => {
      var __defProp = Object.defineProperty;
      var __getOwnPropDesc = Object.getOwnPropertyDescriptor;
      var __getOwnPropNames = Object.getOwnPropertyNames;
      var __hasOwnProp = Object.prototype.hasOwnProperty;
      var __esm = (fn, res, err) => function __init() {
        if (err) throw err[0];
        try {
          return fn && (res = (0, fn[__getOwnPropNames(fn)[0]])(fn = 0)), res;
        } catch (e) {
          throw err = [e], e;
        }
      };
      var __commonJS = (cb, mod) => function __require() {
        try {
          return mod || (0, cb[__getOwnPropNames(cb)[0]])((mod = { exports: {} }).exports, mod), mod.exports;
        } catch (e) {
          throw mod = 0, e;
        }
      };
      var __export = (target, all) => {
        for (var name in all)
          __defProp(target, name, { get: all[name], enumerable: true });
      };
      var __copyProps = (to, from, except, desc) => {
        if (from && typeof from === "object" || typeof from === "function") {
          for (let key of __getOwnPropNames(from))
            if (!__hasOwnProp.call(to, key) && key !== except)
              __defProp(to, key, { get: () => from[key], enumerable: !(desc = __getOwnPropDesc(from, key)) || desc.enumerable });
        }
        return to;
      };
      var __toCommonJS = (mod) => __copyProps(__defProp({}, "__esModule", { value: true }), mod);

      // src/pkjs/clay/builder/ts/slots/geometry.ts
      function layoutOfPick(pick) {
        return pick >= 0 && pick < LAYOUT_COUNT * 2 ? Math.floor(pick / 2) : LAYOUT_STARDATE;
      }
      function railRightOfPick(pick) {
        const layout = layoutOfPick(pick);
        const mirrors = layout !== LAYOUT_TRANSPORTER && layout !== LAYOUT_KLINGON_TRANSPORTER && layout !== LAYOUT_ROMULAN_TRANSPORTER && layout < LAYOUT_ORBIT;
        return pick >= 0 && pick < LAYOUT_COUNT * 2 && pick % 2 === 1 && mirrors;
      }
      function panelsOf(layout) {
        if (layout === LAYOUT_KLINGON_ENGINEERING || layout === LAYOUT_ROMULAN_ENGINEERING) {
          return LAYOUT_ENGINEERING;
        }
        if (layout === LAYOUT_KLINGON_STARDATE || layout === LAYOUT_ROMULAN_STARDATE || layout === LAYOUT_ORBIT || layout === LAYOUT_KLINGON_ORBIT || layout === LAYOUT_ROMULAN_ORBIT) {
          return LAYOUT_STARDATE;
        }
        if (layout === LAYOUT_KLINGON_TACTICAL || layout === LAYOUT_ROMULAN_TACTICAL) {
          return LAYOUT_TACTICAL;
        }
        return layout === LAYOUT_ROMULAN_TRANSPORTER ? LAYOUT_KLINGON_TRANSPORTER : layout;
      }
      function cultureOf(layout) {
        if (layout === LAYOUT_KLINGON_TRANSPORTER || layout === LAYOUT_KLINGON_ENGINEERING || layout === LAYOUT_KLINGON_STARDATE || layout === LAYOUT_KLINGON_TACTICAL || layout === LAYOUT_KLINGON_ORBIT) {
          return "klingon";
        }
        if (layout === LAYOUT_ROMULAN_TRANSPORTER || layout === LAYOUT_ROMULAN_ENGINEERING || layout === LAYOUT_ROMULAN_STARDATE || layout === LAYOUT_ROMULAN_TACTICAL || layout === LAYOUT_ROMULAN_ORBIT) {
          return "romulan";
        }
        return null;
      }
      function gridFor(layout) {
        const grids = [
          STARDATE_GRID,
          TACTICAL_GRID,
          ENGINEERING_GRID,
          TRANSPORTER_GRID,
          KLINGON_TRANSPORTER_GRID,
          ENGINEERING_GRID,
          STARDATE_GRID,
          KLINGON_TRANSPORTER_GRID,
          ENGINEERING_GRID,
          STARDATE_GRID,
          TACTICAL_GRID,
          TACTICAL_GRID,
          STARDATE_GRID,
          STARDATE_GRID,
          STARDATE_GRID
        ];
        return grids[layout] || STARDATE_GRID;
      }
      function areaCellCount(grid) {
        return grid.cols * grid.rows;
      }
      function cellCount(grid) {
        return areaCellCount(grid) * grid.areas;
      }
      function onceGroup(id) {
        for (let group = 0; group < ONCE_GROUPS.length; group++) {
          if (ONCE_GROUPS[group].indexOf(id) >= 0) {
            return group;
          }
        }
        return -1;
      }
      function areaOf(slot, grid) {
        return Math.floor(slot / areaCellCount(grid));
      }
      function colOf(slot, grid) {
        return Math.floor(slot % areaCellCount(grid) / grid.rows);
      }
      function rowOf(slot, grid) {
        return slot % areaCellCount(grid) % grid.rows;
      }
      function slotAt(col, row, grid, area = 0) {
        if (col < 0 || col >= grid.cols || row < 0 || row >= grid.rows || area < 0 || area >= grid.areas) {
          return -1;
        }
        return area * areaCellCount(grid) + col * grid.rows + row;
      }
      function shapeOf(id) {
        return SHAPES[id] || SHAPE_SINGLE;
      }
      function spanOf(shape) {
        return {
          cols: shape === SHAPE_WIDE || shape === SHAPE_FULL ? 2 : 1,
          rows: shape === SHAPE_TALL || shape === SHAPE_FULL ? 2 : 1
        };
      }
      function cellsFor(id, slot, grid) {
        if (!grid.placesClock && UNIQUE_IDS.indexOf(id) >= 0) {
          return null;
        }
        const span = spanOf(shapeOf(id));
        const area = areaOf(slot, grid);
        const col0 = colOf(slot, grid);
        const row0 = rowOf(slot, grid);
        const cells = [];
        for (let col = 0; col < span.cols; col++) {
          for (let row = 0; row < span.rows; row++) {
            const cell = slotAt(col0 + col, row0 + row, grid, area);
            if (cell < 0) {
              return null;
            }
            cells.push(cell);
          }
        }
        return cells.sort((a, b) => a - b);
      }
      function owners(slots, grid) {
        const count = cellCount(grid);
        const owner = [];
        for (let slot = 0; slot < count; slot++) {
          owner.push(-1);
        }
        for (let slot = 0; slot < count; slot++) {
          const id = slots[slot];
          if (id === ID_EMPTY || owner[slot] >= 0) {
            continue;
          }
          const cells = cellsFor(id, slot, grid);
          if (!cells || cells.some((cell) => owner[cell] >= 0)) {
            continue;
          }
          cells.forEach((cell) => {
            owner[cell] = slot;
          });
        }
        return owner;
      }
      var LAYOUT_STARDATE, LAYOUT_TACTICAL, LAYOUT_ENGINEERING, LAYOUT_TRANSPORTER, LAYOUT_KLINGON_TRANSPORTER, LAYOUT_KLINGON_ENGINEERING, LAYOUT_KLINGON_STARDATE, LAYOUT_ROMULAN_TRANSPORTER, LAYOUT_ROMULAN_ENGINEERING, LAYOUT_ROMULAN_STARDATE, LAYOUT_KLINGON_TACTICAL, LAYOUT_ROMULAN_TACTICAL, LAYOUT_ORBIT, LAYOUT_KLINGON_ORBIT, LAYOUT_ROMULAN_ORBIT, LAYOUT_COUNT, STARDATE_GRID, TACTICAL_GRID, ENGINEERING_GRID, TRANSPORTER_GRID, KLINGON_TRANSPORTER_GRID, SLOT_COUNT, ID_EMPTY, ID_SENSORS, ID_WIDE_DAYLIGHT, ID_WIDE_STEPS, ID_FULL_HEART, ID_FULL_STEPS, ID_WIDE_HEART, ID_WIDE_MUSIC, ID_FULL_MUSIC, ID_FULL_AGENDA, ID_WIDE_EVENT, ID_WIDE_HOUR_PROGRESS, ID_WIDE_DAY_PROGRESS, ID_WIDE_WEEK_PROGRESS, ID_WIDE_YEAR_PROGRESS, ID_FULL_FORECAST_HOURLY, ID_FULL_FORECAST_DAILY, ID_WIDE_UV, ID_WIDE_MOON, ID_WIDE_ALARM, ID_WIDE_BEATS, ID_WIDE_STEP_GOAL, ID_WIDE_DISTANCE_GOAL, ID_WIDE_CALORIE_GOAL, ID_WIDE_ACTIVE_GOAL, ID_WIDE_SLEEP_GOAL, ID_WIDE_SUN_NEXT, ID_TALL_STEP_GOAL, ID_TALL_DISTANCE_GOAL, ID_TALL_CALORIE_GOAL, ID_TALL_ACTIVE_GOAL, ID_TALL_SLEEP_GOAL, ID_TALL_HEART, ID_TALL_STEPS_HOURS, ID_TALL_HEART_HOURS, ID_TALL_BATTERY, ID_TALL_ALARM, ID_TALL_BEATS, ID_TALL_SUN_NEXT, ID_TALL_DAYLIGHT, ID_TALL_MOON, ID_TALL_UV, ID_TALL_HOUR_PROGRESS, ID_TALL_DAY_PROGRESS, ID_TALL_WEEK_PROGRESS, ID_TALL_YEAR_PROGRESS, ID_TALL_EVENT, ID_CLOCK, ID_STARDATE, ID_CLOCK_COMPACT, ID_STARDATE_COMPACT, ID_TALL_STOCK, ID_WIDE_STOCK, ID_FULL_STOCK, ID_TALL_CRYPTO, ID_WIDE_CRYPTO, ID_FULL_CRYPTO, ID_TALL_HRV, ID_TALL_HRV_HOURS, ID_TALL_HEART_HRV, ID_TALL_HRV_STATES, ID_WIDE_HRV, ID_WIDE_HRV_RECENT, ID_FULL_HRV, ID_FULL_HRV_TUNING, ID_COUNT, ONCE_GROUPS, UNIQUE_IDS, SHAPE_SINGLE, SHAPE_TALL, SHAPE_WIDE, SHAPE_FULL, SHAPES, SLOT_STORE_CLASS, TACTICAL_STORE_CLASS, ENGINEERING_STORE_CLASS, TRANSPORTER_STORE_CLASS, KLINGON_TRANSPORTER_STORE_CLASS, LIST_STORES;
      var init_geometry = __esm({
        "src/pkjs/clay/builder/ts/slots/geometry.ts"() {
          LAYOUT_STARDATE = 0;
          LAYOUT_TACTICAL = 1;
          LAYOUT_ENGINEERING = 2;
          LAYOUT_TRANSPORTER = 3;
          LAYOUT_KLINGON_TRANSPORTER = 4;
          LAYOUT_KLINGON_ENGINEERING = 5;
          LAYOUT_KLINGON_STARDATE = 6;
          LAYOUT_ROMULAN_TRANSPORTER = 7;
          LAYOUT_ROMULAN_ENGINEERING = 8;
          LAYOUT_ROMULAN_STARDATE = 9;
          LAYOUT_KLINGON_TACTICAL = 10;
          LAYOUT_ROMULAN_TACTICAL = 11;
          LAYOUT_ORBIT = 12;
          LAYOUT_KLINGON_ORBIT = 13;
          LAYOUT_ROMULAN_ORBIT = 14;
          LAYOUT_COUNT = 15;
          STARDATE_GRID = { cols: 2, rows: 2, areas: 1, placesClock: false };
          TACTICAL_GRID = { cols: 2, rows: 2, areas: 3, placesClock: true };
          ENGINEERING_GRID = { cols: 1, rows: 6, areas: 1, placesClock: false };
          TRANSPORTER_GRID = { cols: 2, rows: 2, areas: 2, placesClock: false };
          KLINGON_TRANSPORTER_GRID = { cols: 2, rows: 3, areas: 1, placesClock: false };
          SLOT_COUNT = 4;
          ID_EMPTY = 20;
          ID_SENSORS = 23;
          ID_WIDE_DAYLIGHT = 28;
          ID_WIDE_STEPS = 29;
          ID_FULL_HEART = 30;
          ID_FULL_STEPS = 31;
          ID_WIDE_HEART = 32;
          ID_WIDE_MUSIC = 33;
          ID_FULL_MUSIC = 34;
          ID_FULL_AGENDA = 35;
          ID_WIDE_EVENT = 36;
          ID_WIDE_HOUR_PROGRESS = 41;
          ID_WIDE_DAY_PROGRESS = 42;
          ID_WIDE_WEEK_PROGRESS = 43;
          ID_WIDE_YEAR_PROGRESS = 44;
          ID_FULL_FORECAST_HOURLY = 52;
          ID_FULL_FORECAST_DAILY = 53;
          ID_WIDE_UV = 54;
          ID_WIDE_MOON = 55;
          ID_WIDE_ALARM = 56;
          ID_WIDE_BEATS = 57;
          ID_WIDE_STEP_GOAL = 58;
          ID_WIDE_DISTANCE_GOAL = 59;
          ID_WIDE_CALORIE_GOAL = 60;
          ID_WIDE_ACTIVE_GOAL = 61;
          ID_WIDE_SLEEP_GOAL = 62;
          ID_WIDE_SUN_NEXT = 63;
          ID_TALL_STEP_GOAL = 64;
          ID_TALL_DISTANCE_GOAL = 65;
          ID_TALL_CALORIE_GOAL = 66;
          ID_TALL_ACTIVE_GOAL = 67;
          ID_TALL_SLEEP_GOAL = 68;
          ID_TALL_HEART = 69;
          ID_TALL_STEPS_HOURS = 70;
          ID_TALL_HEART_HOURS = 71;
          ID_TALL_BATTERY = 72;
          ID_TALL_ALARM = 73;
          ID_TALL_BEATS = 74;
          ID_TALL_SUN_NEXT = 75;
          ID_TALL_DAYLIGHT = 76;
          ID_TALL_MOON = 77;
          ID_TALL_UV = 78;
          ID_TALL_HOUR_PROGRESS = 79;
          ID_TALL_DAY_PROGRESS = 80;
          ID_TALL_WEEK_PROGRESS = 81;
          ID_TALL_YEAR_PROGRESS = 82;
          ID_TALL_EVENT = 83;
          ID_CLOCK = 84;
          ID_STARDATE = 85;
          ID_CLOCK_COMPACT = 86;
          ID_STARDATE_COMPACT = 87;
          ID_TALL_STOCK = 90;
          ID_WIDE_STOCK = 91;
          ID_FULL_STOCK = 92;
          ID_TALL_CRYPTO = 94;
          ID_WIDE_CRYPTO = 95;
          ID_FULL_CRYPTO = 96;
          ID_TALL_HRV = 100;
          ID_TALL_HRV_HOURS = 101;
          ID_TALL_HEART_HRV = 102;
          ID_TALL_HRV_STATES = 103;
          ID_WIDE_HRV = 104;
          ID_WIDE_HRV_RECENT = 105;
          ID_FULL_HRV = 106;
          ID_FULL_HRV_TUNING = 107;
          ID_COUNT = 108;
          ONCE_GROUPS = [[ID_CLOCK, ID_CLOCK_COMPACT], [ID_STARDATE, ID_STARDATE_COMPACT]];
          UNIQUE_IDS = ONCE_GROUPS.reduce(function(all, group) {
            return all.concat(group);
          }, []);
          SHAPE_SINGLE = "single";
          SHAPE_TALL = "tall";
          SHAPE_WIDE = "wide";
          SHAPE_FULL = "full";
          SHAPES = {
            [ID_SENSORS]: SHAPE_TALL,
            [ID_WIDE_DAYLIGHT]: SHAPE_WIDE,
            [ID_WIDE_STEPS]: SHAPE_WIDE,
            [ID_WIDE_HEART]: SHAPE_WIDE,
            [ID_WIDE_MUSIC]: SHAPE_WIDE,
            [ID_WIDE_EVENT]: SHAPE_WIDE,
            [ID_WIDE_HOUR_PROGRESS]: SHAPE_WIDE,
            [ID_WIDE_DAY_PROGRESS]: SHAPE_WIDE,
            [ID_WIDE_WEEK_PROGRESS]: SHAPE_WIDE,
            [ID_WIDE_YEAR_PROGRESS]: SHAPE_WIDE,
            [ID_FULL_MUSIC]: SHAPE_FULL,
            [ID_FULL_AGENDA]: SHAPE_FULL,
            [ID_FULL_HEART]: SHAPE_FULL,
            [ID_FULL_STEPS]: SHAPE_FULL,
            [ID_WIDE_UV]: SHAPE_WIDE,
            [ID_WIDE_MOON]: SHAPE_WIDE,
            [ID_WIDE_ALARM]: SHAPE_WIDE,
            [ID_WIDE_BEATS]: SHAPE_WIDE,
            [ID_WIDE_STEP_GOAL]: SHAPE_WIDE,
            [ID_WIDE_DISTANCE_GOAL]: SHAPE_WIDE,
            [ID_WIDE_CALORIE_GOAL]: SHAPE_WIDE,
            [ID_WIDE_ACTIVE_GOAL]: SHAPE_WIDE,
            [ID_WIDE_SLEEP_GOAL]: SHAPE_WIDE,
            [ID_WIDE_SUN_NEXT]: SHAPE_WIDE,
            [ID_FULL_FORECAST_HOURLY]: SHAPE_FULL,
            [ID_FULL_FORECAST_DAILY]: SHAPE_FULL,
            [ID_TALL_STEP_GOAL]: SHAPE_TALL,
            [ID_TALL_DISTANCE_GOAL]: SHAPE_TALL,
            [ID_TALL_CALORIE_GOAL]: SHAPE_TALL,
            [ID_TALL_ACTIVE_GOAL]: SHAPE_TALL,
            [ID_TALL_SLEEP_GOAL]: SHAPE_TALL,
            [ID_TALL_HEART]: SHAPE_TALL,
            [ID_TALL_STEPS_HOURS]: SHAPE_TALL,
            [ID_TALL_HEART_HOURS]: SHAPE_TALL,
            [ID_TALL_BATTERY]: SHAPE_TALL,
            [ID_TALL_ALARM]: SHAPE_TALL,
            [ID_TALL_BEATS]: SHAPE_TALL,
            [ID_TALL_SUN_NEXT]: SHAPE_TALL,
            [ID_TALL_DAYLIGHT]: SHAPE_TALL,
            [ID_TALL_MOON]: SHAPE_TALL,
            [ID_TALL_UV]: SHAPE_TALL,
            [ID_TALL_HOUR_PROGRESS]: SHAPE_TALL,
            [ID_TALL_DAY_PROGRESS]: SHAPE_TALL,
            [ID_TALL_WEEK_PROGRESS]: SHAPE_TALL,
            [ID_TALL_YEAR_PROGRESS]: SHAPE_TALL,
            [ID_TALL_EVENT]: SHAPE_TALL,
            [ID_CLOCK]: SHAPE_FULL,
            [ID_STARDATE]: SHAPE_FULL,
            [ID_CLOCK_COMPACT]: SHAPE_WIDE,
            [ID_STARDATE_COMPACT]: SHAPE_WIDE,
            [ID_TALL_STOCK]: SHAPE_TALL,
            [ID_WIDE_STOCK]: SHAPE_WIDE,
            [ID_FULL_STOCK]: SHAPE_FULL,
            [ID_TALL_CRYPTO]: SHAPE_TALL,
            [ID_WIDE_CRYPTO]: SHAPE_WIDE,
            [ID_FULL_CRYPTO]: SHAPE_FULL,
            [ID_TALL_HRV]: SHAPE_TALL,
            [ID_TALL_HRV_HOURS]: SHAPE_TALL,
            [ID_TALL_HEART_HRV]: SHAPE_TALL,
            [ID_TALL_HRV_STATES]: SHAPE_TALL,
            [ID_WIDE_HRV]: SHAPE_WIDE,
            [ID_WIDE_HRV_RECENT]: SHAPE_WIDE,
            [ID_FULL_HRV]: SHAPE_FULL,
            [ID_FULL_HRV_TUNING]: SHAPE_FULL
          };
          SLOT_STORE_CLASS = [null, "sb-lb", "sb-rt", "sb-rb"];
          TACTICAL_STORE_CLASS = "sb-tac";
          ENGINEERING_STORE_CLASS = "sb-eng";
          TRANSPORTER_STORE_CLASS = "sb-trn";
          KLINGON_TRANSPORTER_STORE_CLASS = "sb-ktr";
          LIST_STORES = {
            [LAYOUT_TACTICAL]: TACTICAL_STORE_CLASS,
            [LAYOUT_ENGINEERING]: ENGINEERING_STORE_CLASS,
            [LAYOUT_TRANSPORTER]: TRANSPORTER_STORE_CLASS,
            [LAYOUT_KLINGON_TRANSPORTER]: KLINGON_TRANSPORTER_STORE_CLASS
          };
        }
      });

      // src/pkjs/clay/builder/ts/setups/codec.ts
      var codec_exports = {};
      __export(codec_exports, {
        LABELS_COUNT: () => LABELS_COUNT,
        NAME_MAX: () => NAME_MAX,
        NO_SETUP: () => NO_SETUP,
        THEME_COUNT: () => THEME_COUNT,
        cleanName: () => cleanName,
        decodeSetup: () => decodeSetup,
        encodeSetup: () => encodeSetup,
        nameFor: () => nameFor,
        panelCountFor: () => panelCountFor
      });
      function panelCountFor(pick) {
        return cellCount(gridFor(panelsOf(layoutOfPick(pick))));
      }
      function encodeSetup(setup) {
        const head = [setup.pick, setup.theme, setup.labels, setup.gaugeLeft, setup.gaugeRight, setup.core];
        return head.join(",") + "|" + setup.panels.join(",");
      }
      function numbers(text) {
        if (!/^[0-9]+(,[0-9]+)*$/.test(text)) {
          return null;
        }
        return text.split(",").map(function(part) {
          return parseInt(part, 10);
        });
      }
      function decodeSetup(code) {
        const halves = (code || "").split("|");
        if (halves.length !== 2) {
          return null;
        }
        const head = numbers(halves[0]);
        const panels = numbers(halves[1]);
        if (!head || head.length !== 6 || !panels) {
          return null;
        }
        const [pick, theme, labels, gaugeLeft, gaugeRight, core] = head;
        const inCatalogue = function(id) {
          return id < ID_COUNT;
        };
        if (pick >= LAYOUT_COUNT * 2 || theme >= THEME_COUNT || labels >= LABELS_COUNT || ![gaugeLeft, gaugeRight, core].every(inCatalogue)) {
          return null;
        }
        if (panels.length !== panelCountFor(pick) || !panels.every(inCatalogue)) {
          return null;
        }
        return { pick, theme, labels, gaugeLeft, gaugeRight, core, panels };
      }
      function themeName(theme, layout) {
        const culture = cultureOf(layout);
        if (theme === 12 && culture !== null) {
          return "Klingon";
        }
        if (theme === 14 && culture === "romulan") {
          return "Romulan";
        }
        return THEME_NAMES[theme] || THEME_NAMES[0];
      }
      function nameFor(setup) {
        const layout = layoutOfPick(setup.pick);
        const mirrored = railRightOfPick(setup.pick) ? " Mirrored" : "";
        return LAYOUT_NAMES[layout] + mirrored + ", " + themeName(setup.theme, layout);
      }
      function cleanName(name) {
        return (name || "").trim().slice(0, NAME_MAX).trim();
      }
      var NO_SETUP, THEME_COUNT, LABELS_COUNT, NAME_MAX, LAYOUT_NAMES, THEME_NAMES;
      var init_codec = __esm({
        "src/pkjs/clay/builder/ts/setups/codec.ts"() {
          init_geometry();
          NO_SETUP = "0";
          THEME_COUNT = 15;
          LABELS_COUNT = 2;
          NAME_MAX = 24;
          LAYOUT_NAMES = [
            "Stardate",
            "Tactical",
            "Engineering",
            "Transporter",
            "Klingon Transporter",
            "Klingon Engineering",
            "Klingon Stardate",
            "Romulan Transporter",
            "Romulan Engineering",
            "Romulan Stardate",
            "Klingon Tactical",
            "Romulan Tactical",
            "Orbit",
            "Klingon Orbit",
            "Romulan Orbit"
          ];
          THEME_NAMES = [
            "Classic",
            "Lower Decks",
            "Lower Decks PADD",
            "Nemesis Blue",
            "Classic Mono",
            "Lower Decks Mono",
            "Lower Decks PADD Mono",
            "Voyager",
            "Voyager Mono",
            "Deep Space Nine",
            "Defiant",
            "Borg Replica",
            "Klingon Replica",
            "Cardassian Replica",
            "Romulan Replica"
          ];
        }
      });

      // src/pkjs/clay/builder/ts/setups/library.ts
      var library_exports = {};
      __export(library_exports, {
        LIBRARY_VERSION: () => LIBRARY_VERSION,
        NONE: () => NONE,
        SETUP_COUNT: () => SETUP_COUNT,
        emptyLibrary: () => emptyLibrary,
        readLibrary: () => readLibrary,
        rebuildFromCodes: () => rebuildFromCodes,
        roleCode: () => roleCode,
        writeLibrary: () => writeLibrary
      });
      function emptyLibrary() {
        const setups = [];
        while (setups.length < SETUP_COUNT) {
          setups.push(null);
        }
        return { v: LIBRARY_VERSION, setups, night: NONE, quiet: NONE };
      }
      function roleRow(value, setups) {
        const row = typeof value === "number" ? value : parseInt(String(value), 10);
        return !isNaN(row) && row >= 0 && row < SETUP_COUNT && setups[row] ? row : NONE;
      }
      function readLibrary(raw) {
        let parsed;
        try {
          parsed = JSON.parse(raw || "") || {};
        } catch (error) {
          parsed = {};
        }
        const library = emptyLibrary();
        const rows = Array.isArray(parsed.setups) ? parsed.setups : [];
        for (let row = 0; row < SETUP_COUNT; row++) {
          const entry = rows[row];
          if (entry && typeof entry === "object" && typeof entry.code === "string" && decodeSetup(entry.code)) {
            library.setups[row] = { name: typeof entry.name === "string" ? cleanName(entry.name) : "", code: entry.code };
          }
        }
        library.night = roleRow(parsed.night, library.setups);
        library.quiet = roleRow(parsed.quiet, library.setups);
        return library;
      }
      function writeLibrary(library) {
        return JSON.stringify(library);
      }
      function roleCode(library, row) {
        const entry = row >= 0 && row < SETUP_COUNT ? library.setups[row] : null;
        return entry ? entry.code : NO_SETUP;
      }
      function rebuildFromCodes(library, night, quiet) {
        const empty = library.setups.every(function(entry) {
          return !entry;
        });
        if (!empty) {
          return library;
        }
        const rebuilt = emptyLibrary();
        let next = 0;
        if (decodeSetup(night)) {
          rebuilt.setups[next] = { name: "", code: night };
          rebuilt.night = next;
          next++;
        }
        if (decodeSetup(quiet)) {
          if (rebuilt.night !== NONE && quiet === night) {
            rebuilt.quiet = rebuilt.night;
          } else {
            rebuilt.setups[next] = { name: "", code: quiet };
            rebuilt.quiet = next;
          }
        }
        return rebuilt;
      }
      var SETUP_COUNT, LIBRARY_VERSION, NONE;
      var init_library = __esm({
        "src/pkjs/clay/builder/ts/setups/library.ts"() {
          init_codec();
          SETUP_COUNT = 5;
          LIBRARY_VERSION = 1;
          NONE = -1;
        }
      });

      // src/pkjs/clay/builder/ts/slots/codec.ts
      function parseId(text) {
        const n = parseInt(text || "", 10);
        return isNaN(n) || n < 0 ? ID_EMPTY : n;
      }
      function formatId(id) {
        return String(id);
      }
      function storeByClass(root, cls) {
        const doc = root.ownerDocument || document;
        return doc.querySelector("." + cls);
      }
      function storeFor(root, slot) {
        const cls = SLOT_STORE_CLASS[slot];
        return cls ? storeByClass(root, cls) : null;
      }
      function readSlots(root, ownValue) {
        const slots = [];
        for (let slot = 0; slot < SLOT_COUNT; slot++) {
          const store = storeFor(root, slot);
          slots.push(parseId(store ? store.value : ownValue));
        }
        return sanitize(slots, STARDATE_GRID);
      }
      function writeStore(store, next) {
        if (store && store.value !== next) {
          store.value = next;
          store.dispatchEvent(new Event("change"));
        }
      }
      function writeStores(root, slots) {
        for (let slot = 1; slot < SLOT_COUNT; slot++) {
          writeStore(storeFor(root, slot), formatId(slots[slot]));
        }
      }
      function parseList(text, grid) {
        const source = text || "";
        const picks = [];
        let cursor = 0;
        let readable = true;
        for (let cell = 0; cell < cellCount(grid); cell++) {
          const digits = readable ? /^[0-9]+/.exec(source.slice(cursor)) : null;
          if (!digits) {
            readable = false;
            picks.push(ID_EMPTY);
            continue;
          }
          const id = parseInt(digits[0], 10);
          picks.push(id < ID_COUNT ? id : ID_EMPTY);
          cursor += digits[0].length;
          if (source.charAt(cursor) !== ",") {
            readable = false;
          }
          cursor++;
        }
        return sanitize(picks, grid);
      }
      function formatList(picks) {
        return picks.map(formatId).join(",");
      }
      function readList(root, layout) {
        const store = storeByClass(root, LIST_STORES[layout]);
        return parseList(store ? store.value : "", gridFor(layout));
      }
      function writeList(root, layout, picks) {
        writeStore(storeByClass(root, LIST_STORES[layout]), formatList(picks));
      }
      function sanitize(slots, grid) {
        const count = cellCount(grid);
        const out = slots.slice(0, count);
        while (out.length < count) {
          out.push(ID_EMPTY);
        }
        const kept = owners(out, grid);
        const seen = [];
        for (let slot = 0; slot < count; slot++) {
          const group = onceGroup(out[slot]);
          if (kept[slot] === slot && group >= 0) {
            if (seen.indexOf(group) >= 0) {
              out[slot] = ID_EMPTY;
            } else {
              seen.push(group);
            }
          }
        }
        const owner = owners(out, grid);
        for (let slot = 0; slot < count; slot++) {
          if (owner[slot] !== slot) {
            out[slot] = ID_EMPTY;
          }
        }
        return out;
      }
      var init_codec2 = __esm({
        "src/pkjs/clay/builder/ts/slots/codec.ts"() {
          init_geometry();
        }
      });

      // src/pkjs/clay/builder/ts/slots/watch.ts
      function isRound(platform) {
        return platform === "gabbro";
      }
      var init_watch = __esm({
        "src/pkjs/clay/builder/ts/slots/watch.ts"() {
          init_geometry();
        }
      });

      // src/pkjs/clay/builder/ts/setups/current.ts
      var current_exports = {};
      __export(current_exports, {
        SLOT_BUILDER_KEY: () => SLOT_BUILDER_KEY,
        applyCurrent: () => applyCurrent,
        mirrorKeyFor: () => mirrorKeyFor,
        pictureFor: () => pictureFor,
        readCurrent: () => readCurrent
      });
      function mirrorKeyFor(layout) {
        if ([LAYOUT_STARDATE, LAYOUT_KLINGON_STARDATE, LAYOUT_ROMULAN_STARDATE].indexOf(layout) >= 0) {
          return "APPEARANCE_MIRROR_STARDATE";
        }
        if ([LAYOUT_TACTICAL, LAYOUT_KLINGON_TACTICAL, LAYOUT_ROMULAN_TACTICAL].indexOf(layout) >= 0) {
          return "APPEARANCE_MIRROR_TACTICAL";
        }
        if ([LAYOUT_ENGINEERING, LAYOUT_KLINGON_ENGINEERING, LAYOUT_ROMULAN_ENGINEERING].indexOf(layout) >= 0) {
          return "APPEARANCE_MIRROR_ENGINEERING";
        }
        return null;
      }
      function hasGauges(layout) {
        return [LAYOUT_TRANSPORTER, LAYOUT_KLINGON_TRANSPORTER, LAYOUT_ROMULAN_TRANSPORTER].indexOf(layout) >= 0;
      }
      function hasCore(layout) {
        return [LAYOUT_ENGINEERING, LAYOUT_KLINGON_ENGINEERING, LAYOUT_ROMULAN_ENGINEERING].indexOf(layout) >= 0;
      }
      function numberOf(page, key) {
        const item = page.getItemByMessageKey(key);
        return item ? parseInt(String(item.get()), 10) || 0 : 0;
      }
      function isOn(page, key) {
        const item = key ? page.getItemByMessageKey(key) : void 0;
        return Boolean(item) && String(item ? item.get() : "") === "true";
      }
      function setRow(page, key, value) {
        const item = key ? page.getItemByMessageKey(key) : void 0;
        if (item) {
          item.set(value);
        }
      }
      function readCurrent(page, root) {
        const layout = layoutOfPick(numberOf(page, "APPEARANCE_LAYOUT"));
        const mirrored = isOn(page, mirrorKeyFor(layout));
        const family = panelsOf(layout);
        const builder = page.getItemByMessageKey(SLOT_BUILDER_KEY);
        return {
          pick: layout * 2 + (mirrored ? 1 : 0),
          theme: numberOf(page, "APPEARANCE_THEME"),
          labels: numberOf(page, "APPEARANCE_BAR_LABELS"),
          gaugeLeft: numberOf(page, "APPEARANCE_GAUGE_LEFT"),
          gaugeRight: numberOf(page, "APPEARANCE_GAUGE_RIGHT"),
          core: numberOf(page, "APPEARANCE_ENGINEERING_CORE"),
          panels: family === LAYOUT_STARDATE ? readSlots(root, String(builder ? builder.get() : "")) : readList(root, family)
        };
      }
      function applyCurrent(page, root, setup) {
        const layout = layoutOfPick(setup.pick);
        const family = panelsOf(layout);
        const builder = page.getItemByMessageKey(SLOT_BUILDER_KEY);
        const host = builder && builder.$element ? builder.$element[0] : void 0;
        const reload = function() {
          if (host && typeof host._sbReload === "function") {
            host._sbReload();
          }
        };
        if (family === LAYOUT_STARDATE) {
          writeStores(root, setup.panels);
          setRow(page, SLOT_BUILDER_KEY, String(setup.panels[0]));
        } else {
          writeList(root, family, setup.panels);
          reload();
        }
        setRow(page, mirrorKeyFor(layout), railRightOfPick(setup.pick));
        setRow(page, "APPEARANCE_LAYOUT", layout * 2);
        setRow(page, "APPEARANCE_THEME", setup.theme);
        setRow(page, "APPEARANCE_BAR_LABELS", setup.labels);
        if (hasGauges(layout)) {
          setRow(page, "APPEARANCE_GAUGE_LEFT", setup.gaugeLeft);
          setRow(page, "APPEARANCE_GAUGE_RIGHT", setup.gaugeRight);
        }
        if (hasCore(layout)) {
          setRow(page, "APPEARANCE_ENGINEERING_CORE", setup.core);
        }
        reload();
      }
      function pictureFor(page, setup) {
        const themeRow = page.getItemByMessageKey("APPEARANCE_THEME");
        const previews = themeRow && themeRow.config ? themeRow.config.previews : null;
        const plain = setup.pick - setup.pick % 2;
        const watch = page.meta ? page.meta.activeWatchInfo : null;
        const stands = { [LAYOUT_ORBIT]: LAYOUT_STARDATE, [LAYOUT_KLINGON_ORBIT]: LAYOUT_KLINGON_STARDATE, [LAYOUT_ROMULAN_ORBIT]: LAYOUT_ROMULAN_STARDATE };
        const stand = isRound(watch && watch.platform ? watch.platform : "") ? void 0 : stands[layoutOfPick(setup.pick)];
        const even = stand === void 0 ? plain : stand * 2;
        const byTheme = previews ? previews[String(even)] : null;
        const entry = byTheme ? byTheme[String(setup.theme)] : null;
        let pictures = [];
        if (Array.isArray(entry)) {
          pictures = entry;
        } else if (entry && typeof entry === "object") {
          const names = Object.keys(entry);
          pictures = names.length ? entry[names[0]] : [];
        }
        const shot = Array.isArray(pictures) ? pictures[0] : void 0;
        return typeof shot === "string" && shot.indexOf("data:image/") === 0 ? shot : "";
      }
      var SLOT_BUILDER_KEY;
      var init_current = __esm({
        "src/pkjs/clay/builder/ts/setups/current.ts"() {
          init_codec2();
          init_geometry();
          init_watch();
          SLOT_BUILDER_KEY = "APPEARANCE_SLOT_LEFT_TOP";
        }
      });

      // src/pkjs/clay/builder/ts/setups/init.ts
      var init_exports = {};
      __export(init_exports, {
        init: () => init
      });
      function init() {
        const root = this.$element[0];
        const doc = root.ownerDocument || document;
        const fireChange = this.trigger.bind(this);
        const hidden = root.querySelector(".su-value");
        const rowsEl = root.querySelector(".su-rows");
        const nightEl = root.querySelector(".su-night");
        const quietEl = root.querySelector(".su-quiet");
        const nightValue = root.querySelector(".su-night-value");
        const quietValue = root.querySelector(".su-quiet-value");
        let library = emptyLibrary();
        let page = null;
        function store(cls) {
          return doc.querySelector("." + cls);
        }
        function writeStore2(cls, text) {
          const input = store(cls);
          if (input && input.value !== text) {
            input.value = text;
            input.dispatchEvent(new Event("change"));
          }
        }
        function publish() {
          if (!page) {
            return;
          }
          const text = writeLibrary(library);
          if (hidden.value !== text) {
            hidden.value = text;
            fireChange("change");
          }
          writeStore2(NIGHT_STORE, roleCode(library, library.night));
          writeStore2(QUIET_STORE, roleCode(library, library.quiet));
        }
        function rowName(row) {
          const entry = library.setups[row];
          const setup = entry ? decodeSetup(entry.code) : null;
          return entry && setup ? entry.name || nameFor(setup) : "";
        }
        function showRole(select, value) {
          const chosen = select.options[select.selectedIndex];
          value.textContent = chosen ? chosen.textContent : "";
        }
        function fillRole(select, chosen) {
          select.innerHTML = "";
          const none = doc.createElement("option");
          none.value = String(NONE);
          none.textContent = "None";
          select.appendChild(none);
          library.setups.forEach(function(entry, row) {
            if (entry) {
              const option = doc.createElement("option");
              option.value = String(row);
              option.textContent = row + 1 + ". " + rowName(row);
              select.appendChild(option);
            }
          });
          select.value = String(chosen);
          showRole(select, select === nightEl ? nightValue : quietValue);
        }
        function button(label, onClick, enabled) {
          const el = doc.createElement("button");
          el.type = "button";
          el.className = "sb-btn";
          el.textContent = label;
          el.disabled = !enabled;
          el.addEventListener("click", onClick);
          return el;
        }
        function render() {
          rowsEl.innerHTML = "";
          for (let row = 0; row < SETUP_COUNT; row++) {
            const entry = library.setups[row];
            const setup = entry ? decodeSetup(entry.code) : null;
            const rowEl = doc.createElement("div");
            const pic = doc.createElement("div");
            const main = doc.createElement("div");
            const name = doc.createElement("input");
            const btns = doc.createElement("div");
            rowEl.className = "su-row" + (setup ? "" : " su-empty");
            pic.className = "su-pic";
            const shot = setup && page ? pictureFor(page, setup) : "";
            if (shot) {
              pic.style.backgroundImage = 'url("' + shot + '")';
            }
            main.className = "su-main";
            name.className = "su-name";
            name.type = "text";
            name.maxLength = NAME_MAX;
            name.disabled = !setup;
            name.value = entry ? entry.name : "";
            name.placeholder = setup ? nameFor(setup) : "Empty";
            (function(index) {
              name.addEventListener("change", function() {
                const kept = library.setups[index];
                if (kept) {
                  kept.name = cleanName(name.value);
                  fillRole(nightEl, library.night);
                  fillRole(quietEl, library.quiet);
                  publish();
                }
              });
            })(row);
            btns.className = "su-btns";
            btns.appendChild(button("Save", saveCurrent.bind(null, row), Boolean(page)));
            btns.appendChild(button("Load", load.bind(null, row), Boolean(page && setup)));
            btns.appendChild(button("Clear", clear.bind(null, row), Boolean(page && setup)));
            main.appendChild(name);
            main.appendChild(btns);
            rowEl.appendChild(pic);
            rowEl.appendChild(main);
            rowsEl.appendChild(rowEl);
          }
          fillRole(nightEl, library.night);
          fillRole(quietEl, library.quiet);
        }
        function saveCurrent(row) {
          if (!page) {
            return;
          }
          const kept = library.setups[row];
          library.setups[row] = { name: kept ? kept.name : "", code: encodeSetup(readCurrent(page, root)) };
          render();
          publish();
        }
        function load(row) {
          const entry = library.setups[row];
          const setup = entry ? decodeSetup(entry.code) : null;
          if (page && setup) {
            applyCurrent(page, root, setup);
          }
        }
        function clear(row) {
          library.setups[row] = null;
          library.night = library.night === row ? NONE : library.night;
          library.quiet = library.quiet === row ? NONE : library.quiet;
          render();
          publish();
        }
        nightEl.addEventListener("change", function() {
          library.night = parseInt(nightEl.value, 10);
          showRole(nightEl, nightValue);
          publish();
        });
        quietEl.addEventListener("change", function() {
          library.quiet = parseInt(quietEl.value, 10);
          showRole(quietEl, quietValue);
          publish();
        });
        const hooked = root;
        hooked._suSet = function(value) {
          library = readLibrary(value);
          hidden.value = writeLibrary(library);
          render();
        };
        hooked._suGet = function() {
          return writeLibrary(library);
        };
        hooked._suPage = function(clayPage) {
          const night = store(NIGHT_STORE);
          const quiet = store(QUIET_STORE);
          const watch = clayPage.meta ? clayPage.meta.activeWatchInfo : null;
          root.classList.toggle("su-round", isRound(watch && watch.platform ? watch.platform : ""));
          page = clayPage;
          library = rebuildFromCodes(readLibrary(hidden.value), night ? night.value : "", quiet ? quiet.value : "");
          render();
          publish();
        };
        render();
      }
      var NIGHT_STORE, QUIET_STORE;
      var init_init = __esm({
        "src/pkjs/clay/builder/ts/setups/init.ts"() {
          init_codec();
          init_library();
          init_current();
          init_watch();
          NIGHT_STORE = "lc-night";
          QUIET_STORE = "lc-quiet";
        }
      });

      // src/pkjs/clay/builder/component-entry.js
      var require_component_entry = __commonJS({
        "src/pkjs/clay/builder/component-entry.js"(exports, module) {
          init_codec();
          init_library();
          init_current();
          init_init();
          module.exports = (init_init(), __toCommonJS(init_exports));
        }
      });
      return require_component_entry();
    })();

    __clayComponent.init.call(this);
  }
};
