/**
 * The Layout section: a card for each layout of the open setup's frame style, the line about Orbit, and the
 * picked layout's own rows, Mirrored, Power Core, and the two gauges. The cards wear the picture card's
 * parts, so the skin draws them as it draws the Look page's cards, and the rows are the plugin's own.
 */

import { Section } from '../../../../paf/plugins/settings/app/components/section/section.component.tsx';
import { SelectRow, ToggleRow } from '../../../../paf/plugins/settings/app/rows/settings-rows/settings-rows.component.tsx';
import { useBuild } from './build.context.tsx';
import { GAUGES, cardsFor, orbitLine, ownRows, rowChange } from './layouts';
import { Layer } from './layer.component.tsx';
import { isRound } from '../../models/watch';
import { cardPicture } from './pictures';

interface Props {
  /** The badge naming the setup the section edits, the same one the Look page's other cards wear. */
  badge: string;
}

/**
 * The Layout section, or nothing for an empty setup.
 *
 * @param props The badge naming the open setup.
 * @return The section.
 */
export function LayoutSection({ badge }: Props) {
  const build = useBuild();
  const { look, open, platform } = build;

  if (!look) {
    return null;
  }

  const rows = ownRows(look);
  const round = isRound(platform);
  const line = orbitLine(look, platform);
  const set = (row: 'mirror' | 'core' | 'gaugeLeft' | 'gaugeRight', value: boolean | number) =>
    build.change(rowChange(open, row, value));

  return (
    <Section id="layout" title="Layout" status={badge}>
      <div class={'lb-cards' + (round ? ' is-round' : '')} role="group" aria-label="Layout">
        {cardsFor(look, platform).map((card) => (
          <button
            key={card.layout}
            type="button"
            class="lb-card"
            data-part="picture-card"
            aria-pressed={card.picked}
            onClick={() => !card.picked && build.change({ type: 'layout', setup: open, layout: card.layout })}
          >
            <span class={'lb-card-picture' + (round ? ' is-round' : '')} data-part="picture-card-shot">
              <Layer picture={cardPicture(card.layout, look, platform)} />
            </span>
            <span class="lb-card-name" data-part="picture-card-name">
              {card.name}
            </span>
          </button>
        ))}
      </div>
      {line && <p class="lb-hint">{line}</p>}
      {rows.mirror && <ToggleRow label="Mirrored" help="Moves the rail to the right side." value={look.mirrored} onChange={(on) => set('mirror', on)} />}
      {rows.core && (
        <SelectRow
          label="Power Core"
          help="What the power core down the rail shows. The word above its reading tells you which."
          value={String(look.core)}
          options={GAUGES}
          onChange={(id) => set('core', parseInt(id, 10))}
        />
      )}
      {rows.gauges && (
        <SelectRow
          label="Left Gauge"
          help="What the left gauge shows. The word at its top tells you which."
          value={String(look.gaugeLeft)}
          options={GAUGES}
          onChange={(id) => set('gaugeLeft', parseInt(id, 10))}
        />
      )}
      {rows.gauges && (
        <SelectRow label="Right Gauge" help="What the right gauge shows." value={String(look.gaugeRight)} options={GAUGES} onChange={(id) => set('gaugeRight', parseInt(id, 10))} />
      )}
    </Section>
  );
}

