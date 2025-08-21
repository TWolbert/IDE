import { defineEventHandler } from "./util/defineEventHandler";
import { handleEvent } from "./util/handleEvent";

export interface EventHandler {
  (widgetName: string, event: string, data: any): string | Promise<string>;
}

Bun.listen({
  unix: "/tmp/ide_bun.sock",
  socket: {
    async data(sock, data) {
      const msg = data.toString().trim();
      try {
        const json = JSON.parse(msg);

        sock.write(
          JSON.stringify({
            replyTo: json.id,
            status: "ok",
            message: await handleEvent(json.widgetName, json.event, json.data),
          }) + "\n"
        );
      } catch (e) {
        console.error("Invalid JSON:", msg);
      }
    },
  },
});

defineEventHandler("testButton", "button_click", async (widgetName, event, data) => {
  console.log(`Event received from ${widgetName}:`, event, data);
  return "Lennard is een dikke homo op het tijdstip " + new Date().toISOString();
});

console.log("Bun backend running on /tmp/ide_bun.sock");