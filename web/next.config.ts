import type { NextConfig } from "next";

const nextConfig: NextConfig = {
  output: "export",
  images: {
    unoptimized: true,
    remotePatterns: [new URL("https://assets.leetcode.com/uploads/**")],
  },
  trailingSlash: true,
};

export default nextConfig;
