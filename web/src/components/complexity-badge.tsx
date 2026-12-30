import { cn } from "@/lib/cn";
import { MathExpression, MathText } from "@/components/math-text";

interface Props {
  kind: "time" | "space";
  expression: string;
  note?: string;
  className?: string;
}

export function ComplexityBadge({ kind, expression, note, className }: Props) {
  return (
    <div className={cn("min-w-0", className)}>
      <dt className="text-sm text-muted-foreground">
        {kind === "time" ? "Time" : "Space"}
      </dt>
      <dd className="mt-1">
        <MathExpression className="text-2xl leading-tight">{expression}</MathExpression>
        {note ? (
          <p className="mt-1.5 text-sm leading-relaxed text-muted-foreground">
            <MathText>{note}</MathText>
          </p>
        ) : null}
      </dd>
    </div>
  );
}
