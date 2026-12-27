package main

import (
	"math/rand"
	"testing"

	"github.com/sandertv/gophertunnel/minecraft/nbt"
	"github.com/sandertv/gophertunnel/minecraft/protocol"
	"github.com/sandertv/gophertunnel/minecraft/protocol/packet"
)

func TestPopulatePacketNBT(t *testing.T) {
	rng := rand.New(rand.NewSource(42))

	event := &packet.LevelEventGeneric{}
	populatePacket(event, rng, 0)
	eventNBT := append([]byte{0x0a, 0x00}, event.SerialisedEventData...)
	var origin map[string]float32
	if err := nbt.Unmarshal(eventNBT, &origin); err != nil {
		t.Fatal(err)
	}
	if event.EventID != 2026 || len(origin) != 3 || origin["originX"] != 2 || origin["originY"] != 68 || origin["originZ"] != -1 {
		t.Fatalf("unexpected level event %d with NBT %v", event.EventID, origin)
	}

	actors := &packet.AvailableActorIdentifiers{}
	populatePacket(actors, rng, 0)
	var identifiers map[string]any
	if err := nbt.Unmarshal(actors.SerialisedEntityIdentifiers, &identifiers); err != nil {
		t.Fatal(err)
	}
	if list, ok := identifiers["idlist"].([]any); !ok || len(list) != 0 {
		t.Fatalf("expected an empty idlist, got %#v", identifiers)
	}
}

func TestPopulatePacketInventoryResponse(t *testing.T) {
	rng := rand.New(rand.NewSource(42))
	for status := 0; status <= protocol.ItemStackResponseStatusScreenStackError; status++ {
		pk := &packet.ItemStackResponse{}
		populatePacket(pk, rng, status)
		raw, err := safeMarshal(pk)
		if err != nil {
			t.Fatal(err)
		}
		var decoded packet.ItemStackResponse
		if err := safeUnmarshal(&decoded, raw); err != nil {
			t.Fatal(err)
		}
		if len(decoded.Responses) != 1 || decoded.Responses[0].Status != uint8(status) || decoded.Responses[0].RequestID != -1 {
			t.Fatalf("unexpected response for status %d: %+v", status, decoded.Responses)
		}
		containers := decoded.Responses[0].ContainerInfo
		if status != protocol.ItemStackResponseStatusOK {
			if len(containers) != 0 {
				t.Fatalf("error response %d contains inventory changes", status)
			}
			continue
		}
		if len(containers) != 1 || len(containers[0].SlotInfo) != 1 {
			t.Fatalf("success response has no tracked slot: %+v", containers)
		}
		slot := containers[0].SlotInfo[0]
		if slot.Slot != 4 || slot.HotbarSlot != 7 || slot.Count != 1 || slot.StackNetworkID != 5 {
			t.Fatalf("unexpected inventory slot: %+v", slot)
		}
	}
}
