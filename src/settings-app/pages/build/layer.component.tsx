/**
 * One picture of the Build watch: the frame layer, a panel's layer, or a layout card. A mask is painted from
 * its own pixels and a frame layer's. Any other picture is drawn as it is.
 */

import type { ComponentChildren } from 'preact';
import { useLayoutEffect, useMemo, useRef, useState } from 'preact/hooks';
import { useIndexed } from '../../../../paf/plugins/settings/app/pictures/indexed';
import { usePicture } from '../../../../paf/plugins/settings/app/pictures/source';
import type { MaskPaint, Place, WatchPicture } from './pictures';

interface Props {
  picture: WatchPicture;
  /** What shows while the picture is on its way, or in its place when it will not load. */
  fallback?: ComponentChildren;
}

/**
 * A picture drawn to fill its box, its pixels kept square.
 *
 * @param props The picture, and what stands in for it.
 * @return The picture.
 */
export function Layer({ picture, fallback = null }: Props) {
  if (picture.paint) {
    return <Masked picture={picture} paint={picture.paint} fallback={fallback} />;
  }

  return <Shot picture={picture} fallback={fallback} />;
}

/** Where a picture sits in its box, for one that reaches a little past it. */
function placeStyle(place: Place | undefined) {
  if (!place) {
    return undefined;
  }

  return {
    left: place.left * 100 + '%',
    top: place.top * 100 + '%',
    width: place.width * 100 + '%',
    height: place.height * 100 + '%',
  };
}

/** A mask painted over its frame layer, both read through the shell's indexed pictures. */
function Masked({ picture, paint, fallback }: Props & { paint: MaskPaint }) {
  const mask = useIndexed(picture.name);
  const frame = useIndexed(paint.frame);
  const canvas = useRef<HTMLCanvasElement>(null);
  const ready = mask !== undefined && mask !== 'failed' && frame !== undefined && frame !== 'failed';
  // a source hands over a fresh painter on every draw, so the paint follows the key rather than the function
  const painted = useMemo(() => (ready ? paint.paint(mask, frame) : null), [mask, frame, paint.key]);

  useLayoutEffect(() => {
    const node = canvas.current;
    const context = node ? node.getContext('2d') : null;

    if (!node || !context || !painted) {
      return;
    }

    node.width = painted.width;
    node.height = painted.height;
    context.putImageData(new ImageData(painted.rgba, painted.width, painted.height), 0, 0);
  }, [painted]);

  // a picture that reads back with an index past its table would paint wrong, so the stand-in shows instead
  if (!painted) {
    return <>{fallback}</>;
  }

  return <canvas class="lb-layer" style={placeStyle(picture.place)} ref={canvas} aria-hidden="true" />;
}

/** A picture drawn as it is. */
function Shot({ picture, fallback }: Props) {
  const address = usePicture(picture.name);
  const [failed, setFailed] = useState<string | null>(null);

  if (address === undefined || failed === address) {
    return <>{fallback}</>;
  }

  return (
    <img
      class={'lb-layer' + (picture.flip ? ' is-flipped' : '')}
      style={placeStyle(picture.place)}
      src={address}
      alt=""
      draggable={false}
      onError={() => setFailed(address)}
    />
  );
}
