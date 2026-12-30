import Image from "next/image";
import type { ProblemImage as ProblemImageData } from "@/types/solution";

const MAX_WIDTH = 448;

export function ProblemImage({
  image,
  alt,
  className,
}: {
  image: ProblemImageData;
  alt: string;
  className?: string;
}) {
  return (
    <Image
      src={image.src}
      width={image.width}
      height={image.height}
      alt={alt}
      style={{ maxWidth: Math.min(image.width, MAX_WIDTH) }}
      className={`h-auto w-full rounded-lg bg-white ${className ?? ""}`}
    />
  );
}
