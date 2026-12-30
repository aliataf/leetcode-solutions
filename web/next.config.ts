import type { NextConfig } from "next";

const nextConfig: NextConfig = {
  output: "export",
  images: {
    unoptimized: true,
    remotePatterns: [
      new URL("https://assets.leetcode.com/uploads/**"),
      new URL("https://s3-lc-upload.s3.amazonaws.com/uploads/**"),
      new URL("https://upload.wikimedia.org/wikipedia/commons/**"),
    ],
  },
  trailingSlash: true,
};

export default nextConfig;
