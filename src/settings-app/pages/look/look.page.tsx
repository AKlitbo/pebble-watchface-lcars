/**
 * The Look page, where LCARS opens: the open setup's Frame Style, its Layout, its Frame Theme as a grid of
 * pictures, and its Rail's Bar Labels, then Frame Details, the settings the watch keeps once for every look.
 * Each section's badge says whether it is the open setup's or every setup's, as Gridlock's Look does. The
 * style comes first, since it decides which layouts the Layout section offers and which culture's themes
 * lead the grid.
 *
 * Only the open layout's fifteen previews and the three style cards load, and a picture comes over the
 * bridge the first time a card draws it.
 */

import { memo } from 'preact/compat';
import { useMemo } from 'preact/hooks';
import { useFace, useShell } from '../../../../paf/plugins/settings/app/context';
import { PictureCard } from '../../../../paf/plugins/settings/app/components/picture-card/picture-card.component.tsx';
import { Section } from '../../../../paf/plugins/settings/app/components/section/section.component.tsx';
import { SettingsRows } from '../../../../paf/plugins/settings/app/rows/settings-rows/settings-rows.component.tsx';
import type { LcarsChange, LcarsFace } from '../../models/doc';
import { setupName } from '../../../../paf/plugins/settings/app/library/setups';
import { SETUP_RULES } from '../../services/apply';
import { LayoutSection } from '../build/layout-section.component.tsx';
import { drawnLayout, pictureWatch } from '../../models/watch';
import { barLabels, styleCards } from './look.ts';
import { themeGroups } from './names';
import { themePreview } from '../../data/pictures';
import { railRows, railShown } from './rail';
import './look.page.scss';

/** A square watch's pictures, 200 by 228. A round watch's are square and drawn as a circle. */
const ASPECT = '200 / 228';

/** The badge on a section whose settings the watch keeps once for every setup. */
const EVERY_SETUP = 'Every Setup';

interface Props {
  /** The setup open in the builder, which every change here lands in. */
  open: number;
  /** Opens the Setups sheet, offered when the open setup is empty. */
  openSetups?: () => void;
}

/**
 * The Look page for the open setup. It stays mounted once opened, so a drag on the builder never redraws it
 * past the Layout section, which reads the builder's state.
 *
 * @param props The open setup, and what opens the Setups sheet.
 * @return The page.
 */
export const LookPage = memo(function Look({ open, openSetups }: Props) {
  const { face, change } = useFace<LcarsFace, LcarsChange>();
  const { page, platform, written } = useShell<LcarsFace, LcarsChange, unknown, never>();
  const setup = face.setups[open];
  const look = setup ? setup.look : null;
  // the same name the Setups pill shows
  const badge = 'On ' + setupName(SETUP_RULES, face, open);
  const rail = useMemo(() => railRows(page), [page]);
  const labels = useMemo(() => barLabels(page), [page]);
  const railSection = { id: 'look-rail-rows', title: 'Frame Details', rows: railShown(rail, written.values, look, platform) };
  const watch = pictureWatch(platform);
  const round = watch === 'gabbro';

  if (!look) {
    return (
      <div class="look">
        <Section id="look-style" title="Frame Style" status={badge}>
          <p class="look-help">Setup {open + 1} is empty. Pick what it starts from in Setups, then choose its look here.</p>
          {openSetups && (
            <button type="button" class="look-button" data-part="button" onClick={openSetups}>
              Open Setups
            </button>
          )}
        </Section>
        {railSection.rows.length > 0 && (
          <Section id="look-details" title="Frame Details" status={EVERY_SETUP}>
            <SettingsRows section={railSection} />
          </Section>
        )}
      </div>
    );
  }

  return (
    <div class="look">
      <Section id="look-style" title="Frame Style" status={badge}>
        <div class="look-cards is-styles">
          {styleCards(look.layout, watch).map((card) => (
            <PictureCard key={card.style} name={card.name} picture={card.picture} aspect={ASPECT} round={round} picked={card.picked} onPick={() => change({ type: 'style', setup: open, style: card.style })} />
          ))}
        </div>
        <p class="look-help">Every layout comes in all three styles, and every theme works with each.</p>
      </Section>

      <LayoutSection badge={badge} />

      <Section id="look-theme" title="Frame Theme" status={badge}>
        {themeGroups(look.layout).map((group) => (
          <div key={group.id} class="look-group" role="group" aria-labelledby={'look-group-' + group.id}>
            <h3 class="look-group-title" data-part="row-heading" id={'look-group-' + group.id}>
              {group.title}
            </h3>
            <div class="look-cards is-themes">
              {group.themes.map((card) => (
                <PictureCard key={card.theme} name={card.name} picture={themePreview(drawnLayout(look.layout, watch), card.theme, watch)} aspect={ASPECT} round={round} picked={look.theme === card.theme} onPick={() => change({ type: 'theme', setup: open, theme: card.theme })} />
              ))}
            </div>
          </div>
        ))}
      </Section>

      <Section id="look-rail" title="Rail" status={badge}>
        <div class="look-row">
          <span class="look-row-line">
            <span class="look-row-label" data-part="row-name" id="look-bar-labels">
              {labels.label}
            </span>
            <span class="look-choices" role="group" aria-labelledby="look-bar-labels">
              {/* a tap on the lit choice sends nothing, so it adds no undo step and no save */}
              {labels.choices.map((choice) => (
                <button key={choice.value} type="button" class="look-choice" data-part="chip" aria-pressed={look.labels === choice.value} onClick={() => look.labels !== choice.value && change({ type: 'labels', setup: open, labels: choice.value })}>
                  {choice.label}
                </button>
              ))}
            </span>
          </span>
          {labels.help && <span class="look-row-help">{labels.help}</span>}
        </div>
      </Section>

      {railSection.rows.length > 0 && (
        <Section id="look-details" title="Frame Details" status={EVERY_SETUP}>
          <SettingsRows section={railSection} />
        </Section>
      )}
    </div>
  );
});

