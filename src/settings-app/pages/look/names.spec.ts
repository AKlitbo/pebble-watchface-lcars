/**
 * Specs for the Frame Theme grid's groups and names.
 *
 * The watch keeps the Klingon theme at Klingon Replica's number and the Romulan theme at Romulan
 * Replica's, so the names are all a wearer has to go by. Worth pinning is which number reads as what on
 * each frame style, and that a culture's own theme leads the grid on its layouts and nowhere else.
 */

import { describe, test, expect } from 'vitest';
import { themeGroups } from './names';
import { LAYOUT_KLINGON_STARDATE, LAYOUT_KLINGON_TACTICAL, LAYOUT_ROMULAN_ENGINEERING, LAYOUT_STARDATE } from '../../models/geometry';

/** Each group as its title and its themes' names, the way the grid reads top to bottom. */
function shown(layout: number): string[] {
  return themeGroups(layout).map((group) => group.title + ': ' + group.themes.map((card) => card.theme + ' ' + card.name).join(', '));
}

describe('themeGroups', () => {
  /** Starfleet's grid is the Clay picker's list cut into three, with every replica under its own name. */
  test('groups a Starfleet layout as Starfleet, Mono, and Replicas', () => {
    const result = shown(LAYOUT_STARDATE);

    expect(result).toEqual([
      'Starfleet: 0 Classic, 3 Nemesis Blue, 9 Deep Space Nine, 10 Defiant, 7 Voyager, 1 Lower Decks, 2 Lower Decks PADD',
      'Mono: 4 Classic Mono, 8 Voyager Mono, 5 Lower Decks Mono, 6 Lower Decks PADD Mono',
      'Replicas: 11 Borg Replica, 12 Klingon Replica, 13 Cardassian Replica, 14 Romulan Replica',
    ]);
  });

  /** A Klingon layout opens on theme 12, so it has to lead and read Klingon, or the wearer hunts for a Replica. */
  test('leads a Klingon layout with theme 12 named Klingon', () => {
    const result = shown(LAYOUT_KLINGON_STARDATE);

    expect(result[0]).toBe('Klingon: 12 Klingon');
  });

  /** Theme 12 leads the grid, so a second card for it among the replicas would offer one theme twice. */
  test('takes theme 12 out of the replicas on a Klingon layout', () => {
    const result = shown(LAYOUT_KLINGON_TACTICAL);

    expect(result[3]).toBe('Replicas: 11 Borg Replica, 13 Cardassian Replica, 14 Romulan Replica');
  });

  /**
   * A Romulan layout draws theme 12's frame in the Klingon colours, so it reads Klingon in its own place
   * while theme 14 leads as Romulan.
   */
  test('leads a Romulan layout with theme 14 named Romulan and calls 12 Klingon', () => {
    const result = shown(LAYOUT_ROMULAN_ENGINEERING);

    expect([result[0], result[3]]).toEqual(['Romulan: 14 Romulan', 'Replicas: 11 Borg Replica, 12 Klingon, 13 Cardassian Replica']);
  });
});
