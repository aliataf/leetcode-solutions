import type { Metadata } from "next";
import { notFound } from "next/navigation";
import Link from "next/link";
import { ArrowLeft, ChevronDown, ExternalLink } from "lucide-react";
import { DifficultyBadge } from "@/components/difficulty-badge";
import { TopicBadge } from "@/components/topic-badge";
import { ComplexityBadge } from "@/components/complexity-badge";
import { CodeBlock } from "@/components/code-block";
import { GithubIcon } from "@/components/icons";
import { JsonLd } from "@/components/json-ld";
import { Constraint, MathText } from "@/components/math-text";
import { ProblemImage } from "@/components/problem-image";
import { getAllSlugs, getAllSolutions, getSolutionBySlug } from "@/lib/solutions";
import { problemJsonLd, problemMetadata } from "@/lib/seo";
import type { Solution } from "@/types/solution";

interface PageParams {
  params: Promise<{ slug: string }>;
}

export function generateStaticParams() {
  return getAllSlugs().map((slug) => ({ slug }));
}

export async function generateMetadata({ params }: PageParams): Promise<Metadata> {
  const { slug } = await params;
  const s = getSolutionBySlug(slug);
  if (!s) return { title: "Not found", robots: { index: false } };
  return problemMetadata(s);
}

function pickRelated(current: Solution, all: Solution[], limit = 4): Solution[] {
  const sameTopic = all.filter(
    (s) => s.topic === current.topic && s.slug !== current.slug,
  );
  // Prefer same difficulty within the topic, then anything in the topic.
  const sameDifficulty = sameTopic.filter((s) => s.difficulty === current.difficulty);
  const ordered = [
    ...sameDifficulty.sort((a, b) => Math.abs(a.number - current.number) - Math.abs(b.number - current.number)),
    ...sameTopic.filter((s) => s.difficulty !== current.difficulty).sort((a, b) => Math.abs(a.number - current.number) - Math.abs(b.number - current.number)),
  ];
  const seen = new Set<string>();
  const out: Solution[] = [];
  for (const s of ordered) {
    if (seen.has(s.slug)) continue;
    seen.add(s.slug);
    out.push(s);
    if (out.length >= limit) break;
  }
  return out;
}

export default async function ProblemPage({ params }: PageParams) {
  const { slug } = await params;
  const s = getSolutionBySlug(slug);
  if (!s) notFound();

  const related = pickRelated(s, getAllSolutions());
  const solved = s.firstCommittedAt
    ? new Date(s.firstCommittedAt).toLocaleDateString("en-US", {
        year: "numeric",
        month: "long",
        day: "numeric",
      })
    : null;

  return (
    <article className="mx-auto max-w-3xl px-4 py-8 sm:px-6 sm:py-12">
      <JsonLd id={`ld-problem-${s.slug}`} data={problemJsonLd(s)} />

      <nav
        aria-label="Breadcrumb"
        className="mb-6 flex items-center gap-2 text-sm text-muted-foreground"
      >
        <Link
          href="/problems"
          className="inline-flex items-center gap-1 hover:text-foreground"
        >
          <ArrowLeft className="h-3.5 w-3.5" />
          All problems
        </Link>
        <span aria-hidden>/</span>
        <span className="font-mono">#{s.paddedNumber}</span>
      </nav>

      <header className="flex flex-col gap-4 border-b border-border pb-10">
        <h1 className="text-balance text-3xl font-semibold tracking-tight sm:text-4xl">
          {s.title}
        </h1>
        <div className="flex flex-wrap items-center gap-x-5 gap-y-3 text-sm">
          <div className="flex items-center gap-2">
            <DifficultyBadge difficulty={s.difficulty} />
            <TopicBadge topic={s.topic} />
          </div>
          <a
            href={s.link}
            target="_blank"
            rel="noreferrer noopener"
            className="inline-flex items-center gap-1.5 text-muted-foreground transition-colors hover:text-foreground"
          >
            <ExternalLink className="h-3.5 w-3.5" aria-hidden />
            View on LeetCode
          </a>
          <a
            href={s.githubUrl}
            target="_blank"
            rel="noreferrer noopener"
            className="inline-flex items-center gap-1.5 text-muted-foreground transition-colors hover:text-foreground"
          >
            <GithubIcon className="h-3.5 w-3.5" />
            Source on GitHub
          </a>
        </div>
      </header>

      {s.description ? (
        <details open className="group mt-10">
          <summary className="flex cursor-pointer list-none items-center gap-2 [&::-webkit-details-marker]:hidden">
            <h2 className="text-xl font-semibold tracking-tight">Problem description</h2>
            <ChevronDown
              className="h-4 w-4 text-muted-foreground transition-transform group-open:rotate-180 motion-reduce:transition-none"
              aria-hidden
            />
          </summary>
          <p className="mt-4 whitespace-pre-line leading-7">
            <MathText>{s.description}</MathText>
          </p>
          {s.descriptionImage ? (
            <ProblemImage
              image={s.descriptionImage}
              alt={`Illustration for ${s.title}`}
              className="mt-5"
            />
          ) : null}
        </details>
      ) : null}

      {s.examples.length > 0 ? (
        <section className="mt-12">
          <h2 className="text-xl font-semibold tracking-tight">Examples</h2>
          <ol className="mt-4 divide-y divide-border rounded-xl border border-border bg-card">
            {s.examples.map((ex, idx) => (
              <li key={idx} className="p-5 sm:p-6">
                <h3 className="sr-only">Example {idx + 1}</h3>
                {ex.image ? (
                  <ProblemImage
                    image={ex.image}
                    alt={`Diagram for example ${idx + 1} of ${s.title}`}
                    className="mb-5"
                  />
                ) : null}
                <dl className="grid gap-x-4 gap-y-1 sm:grid-cols-[4.5rem_1fr] sm:gap-y-2">
                  <dt className="text-sm leading-6 text-muted-foreground">Input</dt>
                  <dd className="min-w-0 whitespace-pre-wrap font-mono text-sm leading-6 [overflow-wrap:anywhere]">
                    {ex.input}
                  </dd>
                  <dt className="text-sm leading-6 text-muted-foreground">Output</dt>
                  <dd className="min-w-0 whitespace-pre-wrap font-mono text-sm font-medium leading-6 [overflow-wrap:anywhere]">
                    {ex.output}
                  </dd>
                </dl>
                {ex.explanation ? (
                  <p className="mt-3 whitespace-pre-line text-[0.9375rem] leading-relaxed text-muted-foreground sm:pl-[5.5rem]">
                    <MathText>{ex.explanation}</MathText>
                  </p>
                ) : null}
              </li>
            ))}
          </ol>
        </section>
      ) : null}

      {s.constraints.length > 0 ? (
        <section className="mt-12">
          <h2 className="text-xl font-semibold tracking-tight">Constraints</h2>
          <ul className="mt-4 list-disc space-y-1.5 pl-5 leading-7 marker:text-muted-foreground">
            {s.constraints.map((c, idx) => (
              <li key={idx}>
                <Constraint>{c}</Constraint>
              </li>
            ))}
          </ul>
        </section>
      ) : null}

      {s.followUp ? (
        <section className="mt-12">
          <h2 className="text-xl font-semibold tracking-tight">Follow-up</h2>
          <p className="mt-4 leading-7">
            <MathText>{s.followUp}</MathText>
          </p>
        </section>
      ) : null}

      <section className="mt-12">
        <h2 className="text-xl font-semibold tracking-tight">
          <span className="font-normal text-muted-foreground">Approach: </span>
          <MathText>{s.approach.title}</MathText>
        </h2>

        {s.approach.keyInsight ? (
          <p className="mt-4 whitespace-pre-line leading-7">
            <MathText>{s.approach.keyInsight}</MathText>
          </p>
        ) : null}

        {s.approach.summary && !s.approach.strategy ? (
          <p className="mt-4 whitespace-pre-line leading-7">
            <MathText>{s.approach.summary}</MathText>
          </p>
        ) : null}

        {s.approach.strategy && s.approach.strategy.length > 0 ? (
          <ol className="mt-6 space-y-3 leading-7">
            {s.approach.strategy.map((step, idx) => {
              const [text, ...details] = step.split("\n");
              return (
                <li key={idx} className="grid grid-cols-[1.5rem_1fr] gap-x-2">
                  <span className="tabular-nums text-muted-foreground">{idx + 1}.</span>
                  <div className="min-w-0">
                    <MathText>{text}</MathText>
                    {details.length > 0 ? (
                      <ul className="mt-1 list-disc space-y-1 pl-5 marker:text-muted-foreground">
                        {details.map((detail, i) => (
                          <li key={i}>
                            <MathText>{detail}</MathText>
                          </li>
                        ))}
                      </ul>
                    ) : null}
                  </div>
                </li>
              );
            })}
          </ol>
        ) : null}

        {s.approach.strategyNote ? (
          <p className="mt-5 whitespace-pre-line leading-7">
            <MathText>{s.approach.strategyNote}</MathText>
          </p>
        ) : null}

        {s.approach.timeComplexity || s.approach.spaceComplexity ? (
          <dl className="mt-8 grid gap-6 rounded-xl bg-muted/60 p-5 sm:grid-cols-2 sm:gap-8 sm:p-6">
            {s.approach.timeComplexity ? (
              <ComplexityBadge
                kind="time"
                expression={s.approach.timeComplexity}
                note={s.approach.timeComplexityNote}
              />
            ) : null}
            {s.approach.spaceComplexity ? (
              <ComplexityBadge
                kind="space"
                expression={s.approach.spaceComplexity}
                note={s.approach.spaceComplexityNote}
              />
            ) : null}
          </dl>
        ) : null}
      </section>

      <section className="mt-12">
        <h2 className="mb-4 text-xl font-semibold tracking-tight">C++ solution</h2>
        <CodeBlock code={s.code} />
      </section>

      {related.length > 0 ? (
        <section className="mt-12" aria-labelledby="related-problems-heading">
          <h2
            id="related-problems-heading"
            className="mb-4 text-xl font-semibold tracking-tight"
          >
            More {s.topicLabel} problems
          </h2>
          <ul className="grid gap-2 sm:grid-cols-2">
            {related.map((r) => (
              <li key={r.slug}>
                <Link
                  href={`/problems/${r.slug}`}
                  className="group flex items-center gap-3 rounded-lg border border-border bg-card px-4 py-3 transition-colors hover:border-accent hover:bg-muted/50"
                >
                  <span className="font-mono text-xs text-muted-foreground">
                    #{r.paddedNumber}
                  </span>
                  <span className="flex-1 truncate text-sm font-medium group-hover:text-accent">
                    {r.title}
                  </span>
                  <DifficultyBadge difficulty={r.difficulty} />
                </Link>
              </li>
            ))}
          </ul>
        </section>
      ) : null}

      <footer className="mt-10 flex flex-wrap items-center justify-between gap-3 border-t border-border pt-6 text-xs text-muted-foreground">
        {solved ? <span>Solved on {solved}</span> : <span />}
        <a
          href={s.githubUrl}
          target="_blank"
          rel="noreferrer noopener"
          className="inline-flex items-center gap-1.5 hover:text-foreground"
        >
          <GithubIcon className="h-3 w-3" />
          {s.sourcePath}
        </a>
      </footer>
    </article>
  );
}
