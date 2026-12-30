import { Fragment, type ReactNode } from "react";
import { cn } from "@/lib/cn";

const FUNCTIONS = new Set(["log", "min", "max"]);

const BIG_O = String.raw`\bO\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)`;
const POWER = String.raw`(?:\b\d+\^-?\w+|\b\w+\^-?\d+)`;
const INDEXED = String.raw`\b[A-Za-z_]\w*(?:\[(?:[^\[\]]|\[[^\[\]]*\])+\])+(?:\.(?:length|val|size))?`;
const MEMBER = String.raw`\b[A-Za-z_]\w*\.(?:length|val|next|left|right|size)\b(?:\(\))?`;
const CALL = String.raw`\b[a-z]\w*\(\)`;
const CAMEL = String.raw`\b[a-z]+[A-Z]\w*\b`;
const OPERATOR = String.raw`(?<![<>=!])(?:<=|>=|!=)(?!=)`;
const TIMES = String.raw`(?<=[\w)\]]) \* (?=[\w(])`;
const MINUS = String.raw` - (?=\d)`;
const DIFFERENCE = String.raw`(?<=[\w)\]]) - (?=[\w(])`;
const NEGATIVE = String.raw`(?<=^|[\s(\[,])-(?=\d)`;

const PROSE = [BIG_O, POWER, INDEXED, MEMBER, CALL, CAMEL, OPERATOR, TIMES, MINUS, NEGATIVE];
const RELATION = [...PROSE, DIFFERENCE, String.raw`==`, String.raw`\b[A-Za-z]\w*\b`];

const SYMBOLS: Record<string, string> = {
  "<=": "≤",
  ">=": "≥",
  "!=": "≠",
  "==": "=",
  " * ": " × ",
  " - ": " − ",
  "-": "−",
};

function split(text: string, pattern: RegExp, render: (token: string) => ReactNode) {
  const out: ReactNode[] = [];
  let last = 0;
  for (const m of text.matchAll(pattern)) {
    if (m.index > last) out.push(text.slice(last, m.index));
    out.push(<Fragment key={m.index}>{render(m[0])}</Fragment>);
    last = m.index + m[0].length;
  }
  if (last < text.length) out.push(text.slice(last));
  return out;
}

function Power({ base, exponent }: { base: ReactNode; exponent: ReactNode }) {
  return (
    <span className="whitespace-nowrap">
      {base}
      <sup>{exponent}</sup>
    </span>
  );
}

function renderMathToken(token: string): ReactNode {
  if (token === " * ") return "\u2009·\u2009";
  if (token.startsWith("sqrt(")) {
    return (
      <>
        √<span className="border-t border-current">{mathNodes(token.slice(5, -1))}</span>
      </>
    );
  }
  const caret = token.indexOf("^");
  if (caret > 0) {
    return (
      <Power
        base={mathNodes(token.slice(0, caret))}
        exponent={mathNodes(token.slice(caret + 1))}
      />
    );
  }
  if (token === "O" || FUNCTIONS.has(token)) return token;
  return <i>{token}</i>;
}

function mathNodes(text: string) {
  return split(text, /sqrt\([^()]*\)|\w+\^\w+| \* |[A-Za-z]+/g, renderMathToken);
}

export function MathExpression({
  children,
  className,
}: {
  children: string;
  className?: string;
}) {
  return (
    <span className={cn("math", className)}>
      {split(children, new RegExp(BIG_O, "g"), mathNodes)}
    </span>
  );
}

function renderToken(token: string): ReactNode {
  if (token in SYMBOLS) return SYMBOLS[token];
  if (token.startsWith("O(")) return <MathExpression>{token}</MathExpression>;
  const caret = token.indexOf("^");
  if (caret > 0 && !token.includes("[")) {
    return <Power base={token.slice(0, caret)} exponent={token.slice(caret + 1)} />;
  }
  return <code className="identifier">{token}</code>;
}

export function MathText({ children }: { children: string }) {
  return split(children, new RegExp(PROSE.join("|"), "g"), renderToken);
}

export function Constraint({ children }: { children: string }) {
  const isRelation = /<=|>=|==|!=/.test(children);
  const patterns = isRelation ? RELATION : PROSE;
  return split(children, new RegExp(patterns.join("|"), "g"), renderToken);
}
